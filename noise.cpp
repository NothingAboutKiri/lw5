#include "noise.h"

#include <cmath>
#include <random>
#include <stdexcept>
#include <utility>

using namespace std;

namespace {
constexpr int TableSize = 256;
constexpr double Diagonal = 0.7071067811865475;
constexpr double Gradients[8][2] = {
    {1, 0}, {-1, 0}, {0, 1}, {0, -1},
    {Diagonal, Diagonal}, {-Diagonal, Diagonal},
    {Diagonal, -Diagonal}, {-Diagonal, -Diagonal}
};

double Fade(double t) {
    return t * t * t * (t * (6 * t - 15) + 10);
}

double Lerp(double a, double b, double t) {
    return a + t * (b - a);
}

double Dot(int hash, double x, double y) {
    const auto& gradient = Gradients[hash % 8];
    return gradient[0] * x + gradient[1] * y;
}
}

PerlinNoise::PerlinNoise(uint32_t seed) : permutation(TableSize) {
    for (int i = 0; i < TableSize; ++i) {
        permutation[i] = i;
    }
    mt19937 generator(seed);
    for (int i = TableSize - 1; i > 0; --i) {
        uniform_int_distribution<int> pick(0, i);
        swap(permutation[i], permutation[pick(generator)]);
    }
}

int PerlinNoise::Hash(int x, int y) const {
    const auto mask = static_cast<unsigned int>(TableSize - 1);
    const int column = permutation[static_cast<unsigned int>(x) & mask];
    return permutation[static_cast<unsigned int>(column + y) & mask];
}

double PerlinNoise::Sample(double x, double y) const {
    const int left = static_cast<int>(floor(x));
    const int top = static_cast<int>(floor(y));
    const double dx = x - left;
    const double dy = y - top;
    const double u = Fade(dx);
    const double v = Fade(dy);

    const double upper = Lerp(Dot(Hash(left, top), dx, dy),
                              Dot(Hash(left + 1, top), dx - 1, dy), u);
    const double lower = Lerp(Dot(Hash(left, top + 1), dx, dy - 1),
                              Dot(Hash(left + 1, top + 1), dx - 1, dy - 1), u);
    return Lerp(upper, lower, v);
}

FractalNoise::FractalNoise(unique_ptr<Noise> source, int octaves)
    : source(move(source)), octaves(octaves) {
    if (!this->source || octaves < 1 || octaves > 8) {
        throw invalid_argument("Для шума нужен источник и от 1 до 8 октав.");
    }
}

double FractalNoise::Sample(double x, double y) const {
    double result = 0;
    double totalWeight = 0;
    double amplitude = 1;

    for (int i = 0; i < octaves; ++i) {
        result += source->Sample(x, y) * amplitude;
        totalWeight += amplitude;
        x *= 2;
        y *= 2;
        amplitude /= 2;
    }
    return result / totalWeight;
}
