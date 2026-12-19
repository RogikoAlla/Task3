#pragma once

#include <cstdint>
#include <vector>

using BitVector = std::vector<std::uint8_t>;

constexpr int kFieldWidth = 50;
constexpr int kFieldHeight = 50;
constexpr int kChromosomeLength = kFieldWidth * kFieldHeight;
constexpr int kPopulationSize = 100;
constexpr int kLifeSteps = 100;
constexpr int kStagnationLimit = 50;
constexpr double kInitLiveProbability = 0.75;
constexpr double kCrossoverProbability = 0.8;
constexpr double kPmutInit = 1.0 / static_cast<double>(kChromosomeLength);
constexpr int kSeriesCount = 10;
constexpr int kRunsPerSeries = 10;
constexpr int kStationaryPenalty = 10000;
