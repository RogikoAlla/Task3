#include "console/Utf8Console.hpp"
#include "life/LifeEngine.hpp"

#include <cstdio>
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

// Создаёт пустое поле нужного размера.
BitVector emptyField(const LifeEngine& engine) {
    return BitVector(static_cast<std::size_t>(engine.size()), 0);
}

// Ставит значение в клетку (row, col).
void setCell(BitVector& field, const LifeEngine& engine, int row, int col, std::uint8_t value) {
    field[static_cast<std::size_t>(engine.index(row, col))] = value;
}

// Читает значение клетки (row, col).
std::uint8_t getCell(const BitVector& field, const LifeEngine& engine, int row, int col) {
    return field[static_cast<std::size_t>(engine.index(row, col))];
}

// Ставит планер из задания, начиная с клетки (row, col).
void placeGlider(BitVector& field, const LifeEngine& engine, int row, int col) {
    // Форма из задания:
    // -X-
    // X--
    // XXX
    setCell(field, engine, row + 0, col + 1, 1);
    setCell(field, engine, row + 1, col + 0, 1);
    setCell(field, engine, row + 2, col + 0, 1);
    setCell(field, engine, row + 2, col + 1, 1);
    setCell(field, engine, row + 2, col + 2, 1);
}

}  // namespace

// Проверяет шаг автомата, известные фигуры, границы и чтение матрицы.
int main() {
    enableUtf8Console();
    LifeEngine engine(8, 8);

    {
        // Мигалка: три клетки в ряд через шаг становятся столбцом.
        BitVector field = emptyField(engine);
        setCell(field, engine, 3, 2, 1);
        setCell(field, engine, 3, 3, 1);
        setCell(field, engine, 3, 4, 1);
        const BitVector next = engine.step(field);
        expect(getCell(next, engine, 2, 3) == 1, "мигалка: рождение сверху");
        expect(getCell(next, engine, 4, 3) == 1, "мигалка: рождение снизу");
        expect(getCell(next, engine, 3, 3) == 1, "мигалка: центр жив");
        expect(getCell(next, engine, 3, 2) == 0, "мигалка: левая клетка умерла");
        expect(engine.countLive(next) == 3, "мигалка сохраняет три клетки");
        const BitVector back = engine.step(next);
        expect(engine.equals(back, field), "мигалка возвращается через два шага");
    }

    {
        // Блок 2x2 не должен меняться.
        BitVector field = emptyField(engine);
        setCell(field, engine, 2, 2, 1);
        setCell(field, engine, 2, 3, 1);
        setCell(field, engine, 3, 2, 1);
        setCell(field, engine, 3, 3, 1);
        expect(engine.isStationary(field), "блок стационарен");
        expect(engine.countLive(engine.advance(field, 5)) == 4, "блок живёт пять шагов");
    }

    {
        // Планер из задания за 4 шага сдвигается вниз и влево.
        BitVector field = emptyField(engine);
        placeGlider(field, engine, 1, 3);
        expect(!engine.isStationary(field), "планер нестационарен");
        const BitVector after4 = engine.advance(field, 4);
        BitVector expected = emptyField(engine);
        placeGlider(expected, engine, 2, 2);
        expect(engine.equals(after4, expected), "планер из задания за 4 шага смещается вниз и влево");
    }

    {
        // Блок в углу остаётся блоком: внешних соседей нет.
        LifeEngine border(6, 6);
        BitVector field = emptyField(border);
        setCell(field, border, 0, 0, 1);
        setCell(field, border, 0, 1, 1);
        setCell(field, border, 1, 0, 1);
        setCell(field, border, 1, 1, 1);
        expect(border.isStationary(field), "блок в углу стационарен при пустой рамке");
        expect(border.countNeighbors(field, 0, 0) == 3, "у угловой клетки блока три живых соседа внутри поля");
    }

    {
        // Мигалка на верхней границе не получает соседей сверху.
        LifeEngine border(6, 6);
        BitVector field = emptyField(border);
        setCell(field, border, 0, 2, 1);
        setCell(field, border, 0, 3, 1);
        setCell(field, border, 0, 4, 1);
        const BitVector next = border.step(field);
        expect(border.countLive(next) == 2, "мигалка на верхней границе не получает соседей извне");
        expect(getCell(next, border, 0, 3) == 1, "центр верхней мигалки жив");
        expect(getCell(next, border, 1, 3) == 1, "мигалка на границе родила клетку внутрь поля");
    }

    {
        // Планер должен дойти до края и не получить клетки из-за границы.
        LifeEngine border(10, 10);
        BitVector field = emptyField(border);
        placeGlider(field, border, 4, 4);
        BitVector current = field;
        bool hitBorder = false;
        for (int step = 0; step < 24; ++step) {
            current = border.step(current);
            for (int k = 0; k < 10; ++k) {
                if (getCell(current, border, 9, k) || getCell(current, border, k, 0)) {
                    hitBorder = true;
                }
            }
        }
        expect(hitBorder, "планер доходит до нижней или левой границы поля");
        expect(!border.equals(current, field), "после удара о границу конфигурация меняется");
        expect(border.countLive(current) > 0, "удар о границу не уничтожает поле за счёт внешних клеток");
        for (std::uint8_t cell : current) {
            expect(cell == 0 || cell == 1, "клетка остаётся 0 или 1");
        }
    }

    {
        // Матрица планера должна совпасть с примером из задания и читаться обратно.
        LifeEngine io(3, 3);
        BitVector field = emptyField(io);
        placeGlider(field, io, 0, 0);
        const std::string matrix = io.toMatrix(field);
        expect(matrix == "-X-\nX--\nXXX\n", "матрица планера совпадает с примером задания");
        const std::string path = "test_glider_matrix.txt";
        io.saveMatrix(path, field);
        const BitVector loaded = io.loadMatrix(path);
        expect(io.equals(loaded, field), "загрузка матрицы восстанавливает планер");
        std::remove(path.c_str());
    }

    {
        // Неверная длина конфигурации должна дать исключение.
        bool threw = false;
        try {
            engine.validate(BitVector(3, 0));
        } catch (const std::invalid_argument&) {
            threw = true;
        }
        expect(threw, "неверная длина конфигурации даёт invalid_argument");
    }

    if (gFails == 0) {
        std::cout << "Все проверки движка Жизнь пройдены\n";
        return 0;
    }
    std::cerr << gFails << " проверок не пройдено\n";
    return 1;
}
