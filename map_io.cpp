#include "map_io.h"

#include <chrono>
#include <fstream>
#include <random>
#include <stdexcept>
#include <string>

using namespace std;

namespace {
constexpr int TileSize = 6;
constexpr uint32_t HeaderSize = 54;

void WriteInteger(ostream& output, uint32_t value, int bytes) {
    for (int i = 0; i < bytes; ++i) {
        const auto byte = static_cast<unsigned char>(value & 255);
        output.write(reinterpret_cast<const char*>(&byte), 1);
        value >>= 8;
    }
}

void WriteBitmap(ostream& output, const TerrainMap& map) {
    const int width = map.Width() * TileSize;
    const int height = map.Height() * TileSize;
    const int rowSize = (width * 3 + 3) / 4 * 4;
    const uint32_t imageSize = rowSize * height;

    output.write("BM", 2);
    WriteInteger(output, HeaderSize + imageSize, 4);
    WriteInteger(output, 0, 4);
    WriteInteger(output, HeaderSize, 4);
    WriteInteger(output, 40, 4); // размер заголовка BITMAPINFOHEADER
    WriteInteger(output, width, 4);
    WriteInteger(output, height, 4);
    WriteInteger(output, 1, 2);  // одна плоскость
    WriteInteger(output, 24, 2); // три байта BGR на пиксель
    WriteInteger(output, 0, 4);  // без сжатия
    WriteInteger(output, imageSize, 4);
    for (int i = 0; i < 4; ++i) {
        WriteInteger(output, 0, 4); // разрешение и размер палитры не заданы
    }

    Vector<unsigned char> row(rowSize);
    // При положительной высоте BMP записывает строки снизу вверх.
    for (int y = map.Height() - 1; y >= 0; --y) {
        for (int x = 0; x < map.Width(); ++x) {
            const TerrainInfo& color = GetTerrainInfo(map.At(x, y));
            for (int pixel = 0; pixel < TileSize; ++pixel) {
                const int offset = (x * TileSize + pixel) * 3;
                row[offset] = color.blue;
                row[offset + 1] = color.green;
                row[offset + 2] = color.red;
            }
        }
        for (int pixel = 0; pixel < TileSize; ++pixel) {
            output.write(reinterpret_cast<const char*>(&row[0]), rowSize);
        }
    }
}
}

void PrintMap(ostream& output, const TerrainMap& map) {
    Vector<int> counts(static_cast<size_t>(Terrain::Count));
    for (int y = 0; y < map.Height(); ++y) {
        for (int x = 0; x < map.Width(); ++x) {
            const Terrain terrain = map.At(x, y);
            output << GetTerrainInfo(terrain).symbol;
            ++counts[static_cast<int>(terrain)];
        }
        output << '\n';
    }

    output << "\nЛегенда и число клеток:\n";
    for (int i = 0; i < static_cast<int>(Terrain::Count); ++i) {
        const TerrainInfo& info = GetTerrainInfo(static_cast<Terrain>(i));
        output << info.symbol << " — " << info.name << " (" << counts[i] << ")\n";
    }
}

void SaveMap(const filesystem::path& path, const TerrainMap& map) {
    if (path.has_parent_path()) {
        filesystem::create_directories(path.parent_path());
    }
    auto temporary = path;
    const auto stamp = chrono::steady_clock::now().time_since_epoch().count();
    temporary += "." + to_string(stamp) + "-" + to_string(random_device{}()) + ".tmp";
    try {
        ofstream output(temporary, ios::binary);
        output.exceptions(ios::failbit | ios::badbit);
        WriteBitmap(output, map);
        output.close();
        filesystem::rename(temporary, path);
    } catch (...) {
        error_code ignored;
        filesystem::remove(temporary, ignored);
        throw;
    }
}
