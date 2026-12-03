#include "terrain.h"

#include <algorithm>
#include <stdexcept>

using namespace std;

namespace {
constexpr TerrainInfo Legend[] = {
    {'~', "море",     37,  89, 143},
    {'.', "берег",   215, 196, 146},
    {',', "равнина", 133, 171,  88},
    {'T', "лес",      49, 112,  69},
    {':', "пустыня", 209, 157,  77},
    {'^', "горы",    116, 105,  97},
    {'*', "снег",    239, 241, 238}
};
static_assert(sizeof(Legend) / sizeof(Legend[0]) == static_cast<size_t>(Terrain::Count));

size_t MapSize(int width, int height) {
    if (width < 1 || width > MaxWidth || height < 1 || height > MaxHeight) {
        throw invalid_argument("Размеры карты вне допустимого диапазона.");
    }
    return static_cast<size_t>(width) * height;
}

Terrain Classify(double elevation, double moisture) {
    if (elevation < 0.44) return Terrain::Sea;
    if (elevation < 0.47) return Terrain::Sand;
    if (elevation >= 0.69) return Terrain::Snow;
    if (elevation >= 0.59) return Terrain::Mountain;
    if (moisture < 0.445) return Terrain::Desert;
    if (moisture >= 0.53) return Terrain::Forest;
    return Terrain::Plain;
}
}

const TerrainInfo& GetTerrainInfo(Terrain terrain) {
    return Legend[static_cast<int>(terrain)];
}

TerrainMap::TerrainMap(int width, int height, const Noise& elevation, const Noise& moisture)
    : width(width), height(height), cells(MapSize(width, height)) {
    const double scale = max(1.0, min(width, height) / 4.0);

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            // Сдвиг от узлов решётки нужен и для карт размером в одну клетку.
            const double px = (x + 0.5) / scale;
            const double py = (y + 0.5) / scale;
            const double h = clamp(0.5 + elevation.Sample(px, py), 0.0, 1.0);
            const double m = clamp(0.5 + moisture.Sample(px + 19.25, py + 37.5), 0.0, 1.0);
            cells[y * width + x] = Classify(h, m);
        }
    }
}

int TerrainMap::Width() const {
    return width;
}

int TerrainMap::Height() const {
    return height;
}

Terrain TerrainMap::At(int x, int y) const {
    if (x < 0 || x >= width || y < 0 || y >= height) {
        throw out_of_range("Координаты вне карты.");
    }
    return cells[y * width + x];
}
