#include "ga/LifeSurvival.hpp"

#include <stdexcept>
#include <utility>

// Запоминает движок, число шагов и штраф. Штраф должен быть больше максимума живых клеток.
LifeSurvival::LifeSurvival(LifeEngine engine, int steps, int penalty)
    : engine_(std::move(engine)), steps_(steps), penalty_(penalty) {
    if (steps_ < 0) {
        throw std::invalid_argument("Число шагов автомата не может быть отрицательным");
    }
    if (penalty_ <= engine_.size()) {
        throw std::invalid_argument("Штраф должен быть больше максимального числа живых клеток");
    }
}

// Прогоняет автомат, считает критерий и при необходимости добавляет штраф.
Evaluation LifeSurvival::evaluate(const BitVector& individual) const {
    Evaluation result;
    result.afterSteps = engine_.advance(individual, steps_);
    result.criterion = engine_.countLive(result.afterSteps);
    result.valid = !engine_.isStationary(result.afterSteps);
    result.survival = static_cast<double>(result.criterion);
    if (!result.valid) {
        result.survival += static_cast<double>(penalty_);  // стационарное решение ухудшаем
    }
    return result;
}
