#pragma once

#include "ga/Crossover.hpp"

// C1: одноточечное скрещивание.
class OnePointCrossover : public Crossover {
public:
    explicit OnePointCrossover(double probability = kCrossoverProbability);
    void apply(BitVector& first, BitVector& second, std::mt19937& rng) const override;

private:
    double probability_;  // вероятность выполнить скрещивание
};
