#include "console/Utf8Console.hpp"
#include "ga/GeneticAlgorithm.hpp"
#include "ga/LifeSurvival.hpp"
#include "ga/OnePointCrossover.hpp"
#include "ga/RandomSelection.hpp"
#include "ga/TailReverseMutation.hpp"
#include "life/LifeEngine.hpp"

#include <chrono>
#include <cmath>
#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <memory>
#include <random>
#include <stdexcept>
#include <string>

namespace {

// Параметры одного запуска. Часть из них нужна только для отладки.
struct Options {
    int series = -1;
    int run = -1;
    double pmut = -1.0;
    int width = kFieldWidth;
    int height = kFieldHeight;
    int steps = kLifeSteps;
    int population = kPopulationSize;
    int stagnation = kStagnationLimit;
    std::string outdir = "results";
    bool hasSeed = false;
    unsigned seed = 0;
};

// Переводит строку в целое число или бросает ошибку.
int parseInt(const std::string& value, const std::string& name) {
    try {
        return std::stoi(value);
    } catch (const std::exception&) {
        throw std::invalid_argument("Некорректное целое значение параметра " + name);
    }
}

// Переводит строку в вещественное число или бросает ошибку.
double parseDouble(const std::string& value, const std::string& name) {
    try {
        return std::stod(value);
    } catch (const std::exception&) {
        throw std::invalid_argument("Некорректное вещественное значение параметра " + name);
    }
}

// Разбирает аргументы командной строки.
Options parseArgs(int argc, char** argv) {
    Options options;
    for (int i = 1; i < argc; ++i) {
        const std::string key = argv[i];
        if (i + 1 >= argc) {
            throw std::invalid_argument("У параметра " + key + " нет значения");
        }
        const std::string value = argv[++i];
        if (key == "--series") {
            options.series = parseInt(value, key);
        } else if (key == "--run") {
            options.run = parseInt(value, key);
        } else if (key == "--pmut") {
            options.pmut = parseDouble(value, key);
        } else if (key == "--width") {
            options.width = parseInt(value, key);
        } else if (key == "--height") {
            options.height = parseInt(value, key);
        } else if (key == "--steps") {
            options.steps = parseInt(value, key);
        } else if (key == "--population") {
            options.population = parseInt(value, key);
        } else if (key == "--stagnation") {
            options.stagnation = parseInt(value, key);
        } else if (key == "--outdir") {
            options.outdir = value;
        } else if (key == "--seed") {
            options.hasSeed = true;
            options.seed = static_cast<unsigned>(parseInt(value, key));
        } else {
            throw std::invalid_argument("Неизвестный параметр " + key);
        }
    }

    if (options.series < 0 || options.series >= kSeriesCount) {
        throw std::invalid_argument("Параметр --series должен быть целым от 0 до 9");
    }
    if (options.run < 1) {
        throw std::invalid_argument("Параметр --run должен быть положительным");
    }
    if (options.pmut < 0.0) {
        options.pmut = kPmutInit * std::pow(1.5, options.series);  // Pmut(i) = 0.0004 * 1.5^i
    }
    return options;
}

// Собирает новое зерно, чтобы запуски не повторяли одну случайную последовательность.
unsigned makeSeed(const Options& options) {
    if (options.hasSeed) {
        return options.seed;
    }
    std::random_device device;
    const auto now = static_cast<unsigned>(
        std::chrono::high_resolution_clock::now().time_since_epoch().count());
    return device() ^ now ^ static_cast<unsigned>(options.series * 1009 + options.run * 9176);
}

// Собирает имя файла матрицы: series_i_run_n_sol.txt или series_i_run_n_sol_after100.txt.
std::string matrixName(const Options& options, const std::string& suffix) {
    return options.outdir + "/series_" + std::to_string(options.series) + "_run_" +
           std::to_string(options.run) + suffix;
}

}  // namespace

// Один запуск ГА: оценка, сохранение матриц, вывод критерия.
int main(int argc, char** argv) {
    enableUtf8Console();
    try {
        const Options options = parseArgs(argc, argv);
        std::filesystem::create_directories(options.outdir);

        const unsigned seed = makeSeed(options);
        std::mt19937 rng(seed);
        std::cerr << "seed=" << seed << " pmut=" << options.pmut << '\n';

        LifeEngine engine(options.width, options.height);
        const int penalty = engine.size() * 4;  // штраф больше максимума живых клеток
        // Собираем вариант 3: S1, C1, M3.
        GeneticAlgorithm ga(std::make_unique<RandomSelection>(),
                            std::make_unique<OnePointCrossover>(),
                            std::make_unique<TailReverseMutation>(),
                            std::make_unique<LifeSurvival>(engine, options.steps, penalty),
                            options.population,
                            engine.size(),
                            options.stagnation);

        const auto started = std::chrono::steady_clock::now();
        const GaResult result = ga.run(rng, options.pmut);
        const auto finished = std::chrono::steady_clock::now();
        const double seconds = std::chrono::duration<double>(finished - started).count();
        std::cerr << "seconds=" << seconds << " generations=" << result.generations << '\n';

        if (!result.foundValid) {
            throw std::runtime_error("Корректное решение не найдено");
        }

        engine.saveMatrix(matrixName(options, "_sol.txt"), result.bestIndividual);
        engine.saveMatrix(matrixName(options, "_sol_after100.txt"), result.bestAfterSteps);
        std::cout << result.bestCriterion << '\n';  // сценарий читает это число
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
