#pragma once

#include "ga/Selection.hpp"

class RandomSelection : public Selection {
public:
    std::vector<int> select(const std::vector<double>& survival, std::mt19937& rng) const override;
};
