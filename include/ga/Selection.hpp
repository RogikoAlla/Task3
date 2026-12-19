#pragma once

#include "ga/Types.hpp"

#include <random>
#include <vector>

class Selection {
public:
    virtual ~Selection() = default;
    virtual std::vector<int> select(const std::vector<double>& survival, std::mt19937& rng) const = 0;
};
