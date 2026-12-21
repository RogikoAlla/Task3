#pragma once

#include "ga/SurvivalFunction.hpp"
#include "life/LifeEngine.hpp"

// Оценка решения через автомат "Жизнь" и штраф за стационарность.
class LifeSurvival : public SurvivalFunction {
public:
    // steps — сколько шагов сделать, penalty — штраф за нарушение ограничения.
    LifeSurvival(LifeEngine engine, int steps = kLifeSteps, int penalty = kStationaryPenalty);

    // Считает критерий и проверяет, что поле после шагов нестационарно.
    Evaluation evaluate(const BitVector& individual) const override;

    int steps() const { return steps_; }      // число шагов автомата
    int penalty() const { return penalty_; }  // величина штрафа

private:
    LifeEngine engine_;
    int steps_;
    int penalty_;
};
