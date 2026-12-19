#pragma once

#include "ga/SurvivalFunction.hpp"
#include "life/LifeEngine.hpp"

class LifeSurvival : public SurvivalFunction {
public:
    LifeSurvival(LifeEngine engine, int steps = kLifeSteps, int penalty = kStationaryPenalty);

    Evaluation evaluate(const BitVector& individual) const override;

    int steps() const { return steps_; }
    int penalty() const { return penalty_; }

private:
    LifeEngine engine_;
    int steps_;
    int penalty_;
};
