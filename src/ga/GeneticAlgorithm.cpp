#include "ga/GeneticAlgorithm.hpp"

#include <stdexcept>
#include <utility>

// Проверяет параметры и забирает операции во владение алгоритма.
GeneticAlgorithm::GeneticAlgorithm(std::unique_ptr<Selection> selection,
                                   std::unique_ptr<Crossover> crossover,
                                   std::unique_ptr<Mutation> mutation,
                                   std::unique_ptr<SurvivalFunction> survival,
                                   int populationSize,
                                   int chromosomeLength,
                                   int stagnationLimit,
                                   double initLiveProbability)
    : selection_(std::move(selection)),
      crossover_(std::move(crossover)),
      mutation_(std::move(mutation)),
      survival_(std::move(survival)),
      populationSize_(populationSize),
      chromosomeLength_(chromosomeLength),
      stagnationLimit_(stagnationLimit),
      initLiveProbability_(initLiveProbability),
      bestCriterion_(0),
      foundValid_(false) {
    if (!selection_ || !crossover_ || !mutation_ || !survival_) {
        throw std::invalid_argument("Генетическому алгоритму нужны все операции и функция выживаемости");
    }
    if (populationSize_ < 2 || populationSize_ % 2 != 0) {
        throw std::invalid_argument("Размер популяции должен быть чётным и не меньше 2");
    }
    if (chromosomeLength_ < 2) {
        throw std::invalid_argument("Длина хромосомы должна быть не меньше 2");
    }
    if (stagnationLimit_ <= 0) {
        throw std::invalid_argument("Предел стагнации должен быть положительным");
    }
    if (initLiveProbability_ < 0.0 || initLiveProbability_ > 1.0) {
        throw std::invalid_argument("Вероятность живой клетки должна быть в диапазоне [0, 1]");
    }
}

// Создаёт популяцию: каждая клетка жива с заданной вероятностью.
void GeneticAlgorithm::initPopulation(std::mt19937& rng) {
    std::bernoulli_distribution live(initLiveProbability_);
    population_.assign(static_cast<std::size_t>(populationSize_),
                       BitVector(static_cast<std::size_t>(chromosomeLength_), 0));
    for (BitVector& individual : population_) {
        for (std::uint8_t& cell : individual) {
            cell = live(rng) ? 1 : 0;
        }
    }
}

// Считает функцию выживаемости для каждой особи текущей популяции.
void GeneticAlgorithm::evaluatePopulation() {
    evaluations_.resize(population_.size());
    for (std::size_t i = 0; i < population_.size(); ++i) {
        evaluations_[i] = survival_->evaluate(population_[i]);
    }
}

// Запоминает лучшее корректное решение. Некорректные особи пропускаются.
void GeneticAlgorithm::updateBest() {
    for (std::size_t i = 0; i < population_.size(); ++i) {
        const Evaluation& evaluation = evaluations_[i];
        if (!evaluation.valid) {
            continue;
        }
        if (!foundValid_ || evaluation.criterion < bestCriterion_) {
            foundValid_ = true;
            bestCriterion_ = evaluation.criterion;
            bestIndividual_ = population_[i];
            bestAfterSteps_ = evaluation.afterSteps;
        }
    }
}

// Собирает следующее поколение: выбор родителей, скрещивание, мутация.
void GeneticAlgorithm::makeNextPopulation(std::mt19937& rng, double pmut) {
    std::vector<double> survival(evaluations_.size());
    for (std::size_t i = 0; i < evaluations_.size(); ++i) {
        survival[i] = evaluations_[i].survival;
    }

    const std::vector<int> parents = selection_->select(survival, rng);
    if (static_cast<int>(parents.size()) != populationSize_) {
        throw std::runtime_error("Селекция должна вернуть столько родителей, сколько особей в популяции");
    }

    std::vector<BitVector> next;
    next.reserve(population_.size());
    for (int i = 0; i < populationSize_; i += 2) {
        // Берём пару родителей, копируем их и получаем двух потомков.
        BitVector first = population_[static_cast<std::size_t>(parents[static_cast<std::size_t>(i)])];
        BitVector second = population_[static_cast<std::size_t>(parents[static_cast<std::size_t>(i + 1)])];
        crossover_->apply(first, second, rng);
        mutation_->apply(first, pmut, rng);
        mutation_->apply(second, pmut, rng);
        next.push_back(std::move(first));
        next.push_back(std::move(second));
    }
    population_.swap(next);
}

// Главный цикл: оценка, запоминание лучшего, смена поколения, проверка останова.
GaResult GeneticAlgorithm::run(std::mt19937& rng, double pmut) {
    foundValid_ = false;
    bestCriterion_ = 0;
    bestIndividual_.clear();
    bestAfterSteps_.clear();

    initPopulation(rng);
    evaluatePopulation();
    updateBest();

    int generations = 0;
    int stagnation = 0;
    while (stagnation < stagnationLimit_) {
        makeNextPopulation(rng, pmut);
        evaluatePopulation();
        const bool hadValid = foundValid_;
        const int previousBest = bestCriterion_;
        updateBest();
        ++generations;
        // Если лучший критерий улучшился, счётчик стагнации сбрасывается.
        if (foundValid_ && (!hadValid || bestCriterion_ < previousBest)) {
            stagnation = 0;
        } else {
            ++stagnation;
        }
    }

    GaResult result;
    result.bestIndividual = bestIndividual_;
    result.bestAfterSteps = bestAfterSteps_;
    result.bestCriterion = bestCriterion_;
    result.generations = generations;
    result.foundValid = foundValid_;
    return result;
}
