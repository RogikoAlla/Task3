#include "ga/TailReverseMutation.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

// Делает несколько реверсов хвоста. Среднее число реверсов равно pmut * длина особи.
void TailReverseMutation::apply(BitVector& individual, double pmut, std::mt19937& rng) const {
    if (individual.empty()) {
        throw std::invalid_argument("Нельзя мутировать пустую особь");
    }
    if (pmut < 0.0) {
        throw std::invalid_argument("Интенсивность мутации не может быть отрицательной");
    }

    const double expected = pmut * static_cast<double>(individual.size());
    const int guaranteed = static_cast<int>(std::floor(expected));
    const double fraction = expected - static_cast<double>(guaranteed);

    std::uniform_real_distribution<double> chance(0.0, 1.0);
    int applications = guaranteed;
    if (chance(rng) < fraction) {
        ++applications;  // дробную часть среднего учитываем случайно
    }

    std::uniform_int_distribution<std::size_t> pointDist(0, individual.size() - 1);
    for (int k = 0; k < applications; ++k) {
        const std::size_t point = pointDist(rng);
        std::reverse(individual.begin() + static_cast<std::ptrdiff_t>(point), individual.end());
    }
}
