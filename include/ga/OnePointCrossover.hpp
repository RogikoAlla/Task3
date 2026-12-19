#pragma once

#include "ga/Crossover.hpp"

class OnePointCrossover : public Crossover {
public:
    explicit OnePointCrossover(double probability = kCrossoverProbability);
    void apply(BitVector& first, BitVector& second, std::mt19937& rng) const override;

private:
    double probability_;
};
