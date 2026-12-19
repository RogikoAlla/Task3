#pragma once

#include "ga/Crossover.hpp"
#include "ga/Mutation.hpp"
#include "ga/Selection.hpp"
#include "ga/SurvivalFunction.hpp"
#include "ga/Types.hpp"

#include <memory>
#include <random>
#include <vector>

struct GaResult {
    BitVector bestIndividual;
    BitVector bestAfterSteps;
    int bestCriterion = 0;
    int generations = 0;
    bool foundValid = false;
};

class GeneticAlgorithm {
public:
    GeneticAlgorithm(std::unique_ptr<Selection> selection,
                     std::unique_ptr<Crossover> crossover,
                     std::unique_ptr<Mutation> mutation,
                     std::unique_ptr<SurvivalFunction> survival,
                     int populationSize = kPopulationSize,
                     int chromosomeLength = kChromosomeLength,
                     int stagnationLimit = kStagnationLimit,
                     double initLiveProbability = kInitLiveProbability);

    GaResult run(std::mt19937& rng, double pmut);

private:
    void initPopulation(std::mt19937& rng);
    void evaluatePopulation();
    void updateBest();
    void makeNextPopulation(std::mt19937& rng, double pmut);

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
