#pragma once

#include "ga/Types.hpp"

struct Evaluation {
    double survival = 0.0;
    int criterion = 0;
    bool valid = false;
    BitVector afterSteps;
};

class SurvivalFunction {
public:
    virtual ~SurvivalFunction() = default;
    virtual Evaluation evaluate(const BitVector& individual) const = 0;
};
