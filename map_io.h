#pragma once

#include "terrain.h"
#include <filesystem>
#include <iosfwd>

void PrintMap(std::ostream& output, const TerrainMap& map);
void SaveMap(const std::filesystem::path& path, const TerrainMap& map);
