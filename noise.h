#pragma once

#include "vector.h"
#include <cstdint>
#include <memory>

class Noise {
public:
    virtual ~Noise() = default;
    virtual double Sample(double x, double y) const = 0;
};

class PerlinNoise final : public Noise {
    Vector<int> permutation;

    int Hash(int x, int y) const;

public:
    explicit PerlinNoise(std::uint32_t seed);
    double Sample(double x, double y) const override;
};

class FractalNoise final : public Noise {
    std::unique_ptr<Noise> source;
    int octaves;

public:
    FractalNoise(std::unique_ptr<Noise> source, int octaves);
    double Sample(double x, double y) const override;
};
