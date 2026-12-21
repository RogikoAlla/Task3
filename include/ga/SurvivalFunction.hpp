#pragma once

#include "ga/Types.hpp"

// Результат оценки одной особи.
struct Evaluation {
    double survival = 0.0;  // значение функции выживаемости, меньше — лучше
    int criterion = 0;      // число живых клеток после шагов автомата
    bool valid = false;     // true, если ограничение выполнено
    BitVector afterSteps;   // поле после заданного числа шагов
};

// Абстрактная функция выживаемости.
class SurvivalFunction {
public:
    virtual ~SurvivalFunction() = default;
    // Оценивает одно решение.
    virtual Evaluation evaluate(const BitVector& individual) const = 0;
};
