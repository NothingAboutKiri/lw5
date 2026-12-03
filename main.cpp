#include "map_io.h"

#include <iostream>
#include <limits>
#include <sstream>
#include <string>

using namespace std;

namespace {
bool ReadNumber(const string& label, uint32_t minimum, uint32_t maximum, uint32_t& result) {
    string line;
    while (true) {
        cout << label;
        if (!getline(cin, line)) {
            return false;
        }
        istringstream input(line);
        input >> ws;
        uint32_t value;
        if (input.peek() != '-' && (input >> value)) {
            input >> ws;
            if (input.eof() && value >= minimum && value <= maximum) {
                result = value;
                return true;
            }
        }
        cout << "Введите целое число от " << minimum << " до " << maximum << ".\n";
    }
}

bool GenerateMap() {
    uint32_t width, height, seed;
    if (!ReadNumber("Ширина карты: ", 1, MaxWidth, width) ||
        !ReadNumber("Высота карты: ", 1, MaxHeight, height) ||
        !ReadNumber("Seed генератора: ", 0, numeric_limits<uint32_t>::max(), seed)) {
        return false;
    }

    const FractalNoise elevation(make_unique<PerlinNoise>(seed), 4);
    const FractalNoise moisture(make_unique<PerlinNoise>(seed ^ 0x9E3779B9u), 3);
    const TerrainMap map(static_cast<int>(width), static_cast<int>(height), elevation, moisture);
    const string name = "map_" + to_string(width) + "x" + to_string(height) +
                        "_" + to_string(seed) + ".bmp";
    const filesystem::path path = filesystem::path("maps") / name;

    cout << "\nКарта " << width << " x " << height << ", seed " << seed << "\n\n";
    PrintMap(cout, map);
    SaveMap(path, map);
    cout << "\nКарта сохранена: " << path.generic_string() << '\n';
    return true;
}
}

int main() {
    while (true) {
        cout << "\nЛабораторная работа № 5. Генерация карты\n"
                "1. Сгенерировать карту\n"
                "0. Выход\nВыбор: ";
        string choice;
        if (!getline(cin, choice) || choice == "0") {
            break;
        }
        if (choice != "1") {
            cout << "Ошибка: такого пункта нет.\n";
            continue;
        }
        try {
            if (!GenerateMap()) {
                break;
            }
        } catch (const exception& error) {
            cout << "Ошибка: " << error.what() << '\n';
        }
    }
    return 0;
}
