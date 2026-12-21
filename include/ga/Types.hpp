#pragma once

#include <cstdint>
#include <vector>

// Решение ГА: битовая строка, 0 — пустая клетка, 1 — живая.
using BitVector = std::vector<std::uint8_t>;

constexpr int kFieldWidth = 50;            // ширина поля
constexpr int kFieldHeight = 50;           // высота поля
constexpr int kChromosomeLength = kFieldWidth * kFieldHeight;  // длина особи
constexpr int kPopulationSize = 100;       // размер популяции
constexpr int kLifeSteps = 100;            // число шагов автомата
constexpr int kStagnationLimit = 50;       // останов: столько поколений без улучшения
constexpr double kInitLiveProbability = 0.75;  // вероятность живой клетки в начале
constexpr double kCrossoverProbability = 0.8;  // вероятность скрещивания
constexpr double kPmutInit = 1.0 / static_cast<double>(kChromosomeLength);  // стартовый Pmut
constexpr int kSeriesCount = 10;           // число серий исследования
constexpr int kRunsPerSeries = 10;         // запусков в одной серии
constexpr int kStationaryPenalty = 10000;  // штраф за стационарность
