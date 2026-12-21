#include "ga/OnePointCrossover.hpp"

#include <stdexcept>
#include <utility>

// Сохраняет вероятность скрещивания и проверяет, что она от 0 до 1.
OnePointCrossover::OnePointCrossover(double probability) : probability_(probability) {
    if (probability_ < 0.0 || probability_ > 1.0) {
        throw std::invalid_argument("Вероятность скрещивания должна быть в диапазоне [0, 1]");
    }
}

// С вероятностью probability_ выбирает точку и меняет хвосты двух особей местами.
void OnePointCrossover::apply(BitVector& first, BitVector& second, std::mt19937& rng) const {
    if (first.size() != second.size() || first.size() < 2) {
        throw std::invalid_argument("Для одноточечного скрещивания нужны две строки одинаковой длины не меньше 2");
    }

    std::uniform_real_distribution<double> chance(0.0, 1.0);
    if (chance(rng) > probability_) {
        return;  // скрещивания нет, особи остаются копиями родителей
    }

    std::uniform_int_distribution<std::size_t> pointDist(1, first.size() - 1);
    const std::size_t point = pointDist(rng);
    for (std::size_t i = point; i < first.size(); ++i) {
        std::swap(first[i], second[i]);
    }
}
