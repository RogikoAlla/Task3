#pragma once

#include "ga/Types.hpp"

#include <random>

class Crossover {
public:
    virtual ~Crossover() = default;
    virtual void apply(BitVector& first, BitVector& second, std::mt19937& rng) const = 0;
};
