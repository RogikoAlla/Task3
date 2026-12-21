#pragma once

#include "ga/Types.hpp"

#include <random>

// Абстрактный оператор скрещивания.
class Crossover {
public:
    virtual ~Crossover() = default;
    // Скрещивает двух родителей. Результат записывается в те же векторы.
    virtual void apply(BitVector& first, BitVector& second, std::mt19937& rng) const = 0;
};
