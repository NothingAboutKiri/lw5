#pragma once

#include "noise.h"

inline constexpr int MaxWidth = 160;
inline constexpr int MaxHeight = 80;

enum class Terrain { Sea, Sand, Plain, Forest, Desert, Mountain, Snow, Count };

struct TerrainInfo {
    char symbol;
    const char* name;
    unsigned char red;
    unsigned char green;
    unsigned char blue;
};

const TerrainInfo& GetTerrainInfo(Terrain terrain);

class TerrainMap {
    int width;
    int height;
    Vector<Terrain> cells;

public:
    TerrainMap(int width, int height, const Noise& elevation, const Noise& moisture);
    int Width() const;
    int Height() const;
    Terrain At(int x, int y) const;
};
