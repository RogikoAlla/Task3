#pragma once

#include "ga/Crossover.hpp"
#include "ga/Mutation.hpp"
#include "ga/Selection.hpp"
#include "ga/SurvivalFunction.hpp"
#include "ga/Types.hpp"

#include <memory>
#include <random>
#include <vector>

// Итог одного запуска генетического алгоритма.
struct GaResult {
    BitVector bestIndividual;  // лучшее корректное стартовое решение
    BitVector bestAfterSteps;  // оно же после шагов автомата
    int bestCriterion = 0;     // критерий лучшего решения
    int generations = 0;       // сколько поколений прошло
    bool foundValid = false;   // нашлось ли корректное решение
};

// Головной класс: основной цикл генетического алгоритма.
class GeneticAlgorithm {
public:
    // Принимает операции варианта и функцию выживаемости.
    GeneticAlgorithm(std::unique_ptr<Selection> selection,
                     std::unique_ptr<Crossover> crossover,
                     std::unique_ptr<Mutation> mutation,
                     std::unique_ptr<SurvivalFunction> survival,
                     int populationSize = kPopulationSize,
                     int chromosomeLength = kChromosomeLength,
                     int stagnationLimit = kStagnationLimit,
                     double initLiveProbability = kInitLiveProbability);

    // Запускает алгоритм и возвращает лучшее найденное корректное решение.
    GaResult run(std::mt19937& rng, double pmut);

private:
    void initPopulation(std::mt19937& rng);                 // случайная начальная популяция
    void evaluatePopulation();                              // оценка всех особей
    void updateBest();                                      // обновление лучшего корректного решения
    void makeNextPopulation(std::mt19937& rng, double pmut); // селекция, скрещивание, мутация

    std::unique_ptr<Selection> selection_;
    std::unique_ptr<Crossover> crossover_;
    std::unique_ptr<Mutation> mutation_;
    std::unique_ptr<SurvivalFunction> survival_;
    int populationSize_;
    int chromosomeLength_;
    int stagnationLimit_;
    double initLiveProbability_;

    std::vector<BitVector> population_;
    std::vector<Evaluation> evaluations_;
    BitVector bestIndividual_;
    BitVector bestAfterSteps_;
    int bestCriterion_;
    bool foundValid_;
};
