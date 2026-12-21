#pragma once

#include "ga/Types.hpp"

#include <random>

// Абстрактный оператор мутации.
class Mutation {
public:
    virtual ~Mutation() = default;
    // Мутирует одну особь. pmut задаёт интенсивность мутации.
    virtual void apply(BitVector& individual, double pmut, std::mt19937& rng) const = 0;
};
