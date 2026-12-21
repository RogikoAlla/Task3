#pragma once

#include "ga/Types.hpp"

#include <random>
#include <vector>

// Абстрактный оператор селекции.
class Selection {
public:
    virtual ~Selection() = default;
    // Возвращает индексы родителей для следующего поколения.
    virtual std::vector<int> select(const std::vector<double>& survival, std::mt19937& rng) const = 0;
};
