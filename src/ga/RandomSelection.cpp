#include "ga/RandomSelection.hpp"

#include <stdexcept>

// Для каждого места в новом поколении случайно выбирает индекс родителя.
std::vector<int> RandomSelection::select(const std::vector<double>& survival, std::mt19937& rng) const {
    if (survival.empty()) {
        throw std::invalid_argument("Нельзя выполнить селекцию пустой популяции");
    }

    std::uniform_int_distribution<int> pick(0, static_cast<int>(survival.size()) - 1);
    std::vector<int> parents(survival.size());
    for (std::size_t i = 0; i < parents.size(); ++i) {
        parents[i] = pick(rng);  // качество особи здесь не используется
    }
    return parents;
}
