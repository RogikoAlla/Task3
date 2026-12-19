#pragma once

#include "ga/Types.hpp"

#include <random>

class Mutation {
public:
    virtual ~Mutation() = default;
    virtual void apply(BitVector& individual, double pmut, std::mt19937& rng) const = 0;
};
