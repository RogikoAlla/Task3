#include "ga/GeneticAlgorithm.hpp"
#include "ga/LifeSurvival.hpp"
#include "ga/OnePointCrossover.hpp"
#include "ga/RandomSelection.hpp"
#include "ga/TailReverseMutation.hpp"

#include <iostream>
#include <memory>
#include <random>
#include <string>

namespace {

int gFails = 0;

void expect(bool condition, const std::string& message) {
    if (!condition) {
        std::cerr << "FAIL: " << message << '\n';
        ++gFails;
    }
}

}  // namespace

int main() {
    std::mt19937 rng(12345);

    {
        RandomSelection selection;
        const std::vector<double> survival = {1.0, 2.0, 3.0, 4.0};
        const std::vector<int> parents = selection.select(survival, rng);
        expect(parents.size() == survival.size(), "S1 возвращает столько же родителей, сколько особей");
        for (int index : parents) {
            expect(index >= 0 && index < 4, "S1 выбирает индекс внутри популяции");
        }
    }

    {
        OnePointCrossover crossover(1.0);
        BitVector first(8, 0);
        BitVector second(8, 1);
        crossover.apply(first, second, rng);
        int swapped = 0;
        for (std::size_t i = 0; i < first.size(); ++i) {
            if (first[i] == 1) {
                ++swapped;
            }
        }
        expect(swapped > 0 && swapped < 8, "C1 обменивает хвосты родителей");
    }

    {
        TailReverseMutation mutation;
        BitVector individual = {0, 0, 0, 1, 1, 1};
        mutation.apply(individual, 1.0 / 6.0, rng);
        expect(individual.size() == 6, "M3 сохраняет длину хромосомы");
        for (std::uint8_t cell : individual) {
            expect(cell == 0 || cell == 1, "M3 не порождает значения кроме 0 и 1");
        }
    }

    {
        LifeEngine engine(8, 8);
        GeneticAlgorithm ga(std::make_unique<RandomSelection>(),
                            std::make_unique<OnePointCrossover>(),
                            std::make_unique<TailReverseMutation>(),
                            std::make_unique<LifeSurvival>(engine, 6, 1000),
                            10,
                            64,
                            8,
                            0.75);
        const GaResult result = ga.run(rng, 1.0 / 64.0);
        expect(result.foundValid, "на урезанном поле ГА находит корректное решение");
        expect(result.bestIndividual.size() == 64, "лучшее решение имеет длину поля");
        expect(result.bestAfterSteps.size() == 64, "сохраняется состояние после заданного числа шагов");
        expect(!engine.isStationary(result.bestAfterSteps), "лучшее решение удовлетворяет ограничению");
        expect(engine.countLive(result.bestAfterSteps) == result.bestCriterion,
               "критерий совпадает с числом живых клеток после шагов");
        expect(result.generations >= 8, "останов происходит не раньше предела стагнации");
    }

    if (gFails == 0) {
        std::cout << "Все проверки генетического алгоритма пройдены\n";
        return 0;
    }
    std::cerr << gFails << " проверок не пройдено\n";
    return 1;
}
