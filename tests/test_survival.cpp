#include "console/Utf8Console.hpp"
#include "ga/LifeSurvival.hpp"

#include <iostream>
#include <stdexcept>
#include <string>

namespace {

int gFails = 0;

// Если условие ложно, печатает сообщение и увеличивает счётчик ошибок.
void expect(bool condition, const std::string& message) {
    if (!condition) {
        std::cerr << "FAIL: " << message << '\n';
        ++gFails;
    }
}

}  // namespace

// Проверяет критерий, штраф и отказ при слишком маленьком штрафе.
int main() {
    enableUtf8Console();
    LifeEngine engine(6, 6);
    LifeSurvival survival(engine, 4, 1000);

    // Пустое поле стационарно, поэтому к нулевому критерию добавляется штраф.
    BitVector empty(36, 0);
    const Evaluation emptyEval = survival.evaluate(empty);
    expect(!emptyEval.valid, "пустое поле после шагов стационарно");
    expect(emptyEval.criterion == 0, "на пустом поле критерий равен нулю");
    expect(emptyEval.survival == 1000.0, "к стационарному решению добавляется штраф");

    // Блок тоже стационарен: критерий 4, оценка 4 + штраф.
    BitVector block(36, 0);
    block[engine.index(2, 2)] = 1;
    block[engine.index(2, 3)] = 1;
    block[engine.index(3, 2)] = 1;
    block[engine.index(3, 3)] = 1;
    const Evaluation blockEval = survival.evaluate(block);
    expect(!blockEval.valid, "блок остаётся стационарным");
    expect(blockEval.criterion == 4, "критерий блока равен четырём живым клеткам");
    expect(blockEval.survival == 1004.0, "штраф добавляется к критерию блока");

    // Планер нестационарен, штраф не добавляется.
    BitVector glider(36, 0);
    glider[engine.index(1, 2)] = 1;
    glider[engine.index(2, 1)] = 1;
    glider[engine.index(3, 1)] = 1;
    glider[engine.index(3, 2)] = 1;
    glider[engine.index(3, 3)] = 1;
    const Evaluation gliderEval = survival.evaluate(glider);
    expect(gliderEval.valid, "планер после четырёх шагов нестационарен");
    expect(gliderEval.survival == static_cast<double>(gliderEval.criterion),
           "у корректного решения выживаемость совпадает с критерием");

    // Штраф меньше размера поля принимать нельзя.
    bool threw = false;
    try {
        LifeSurvival bad(engine, 4, 10);
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    expect(threw, "слишком маленький штраф отвергается");

    if (gFails == 0) {
        std::cout << "Все проверки функции выживаемости пройдены\n";
        return 0;
    }
    std::cerr << gFails << " проверок не пройдено\n";
    return 1;
}
