#include "life/LifeEngine.hpp"

#include <fstream>
#include <sstream>
#include <stdexcept>

// Создаёт движок и проверяет, что размер поля положительный.
LifeEngine::LifeEngine(int width, int height) : width_(width), height_(height) {
    if (width_ <= 0 || height_ <= 0) {
        throw std::invalid_argument("Размер поля должен быть положительным");
    }
}

// Клетка (row, col) лежит в векторе по этому индексу.
int LifeEngine::index(int row, int col) const {
    return row * width_ + col;
}

// Если длина вектора не равна числу клеток, дальше считать нельзя.
void LifeEngine::validate(const BitVector& field) const {
    if (static_cast<int>(field.size()) != size()) {
        throw std::invalid_argument("Длина конфигурации не совпадает с размером поля");
    }
}

// Сначала проверяет поле, потом считает соседей.
int LifeEngine::countNeighbors(const BitVector& field, int row, int col) const {
    validate(field);
    return countNeighborsUnchecked(field, row, col);
}

// Смотрит 8 соседних клеток. Если сосед за границей, он просто пропускается.
int LifeEngine::countNeighborsUnchecked(const BitVector& field, int row, int col) const {
    int neighbors = 0;
    for (int dRow = -1; dRow <= 1; ++dRow) {
        const int nRow = row + dRow;
        if (nRow < 0 || nRow >= height_) {
            continue;
        }
        for (int dCol = -1; dCol <= 1; ++dCol) {
            if (dRow == 0 && dCol == 0) {
                continue;  // саму клетку не считаем
            }
            const int nCol = col + dCol;
            if (nCol < 0 || nCol >= width_) {
                continue;
            }
            neighbors += field[static_cast<std::size_t>(index(nRow, nCol))];
        }
    }
    return neighbors;
}

// Строит новое поле по правилам "Жизни". Старое поле не меняется.
void LifeEngine::stepInto(const BitVector& src, BitVector& dst) const {
    validate(src);
    dst.assign(static_cast<std::size_t>(size()), 0);
    for (int row = 0; row < height_; ++row) {
        for (int col = 0; col < width_; ++col) {
            const int neighbors = countNeighborsUnchecked(src, row, col);
            const std::uint8_t alive = src[static_cast<std::size_t>(index(row, col))];
            // Живая клетка остаётся при 2 или 3 соседях, пустая рождается при 3.
            const bool nextAlive = (neighbors == 3) || (alive != 0 && neighbors == 2);
            dst[static_cast<std::size_t>(index(row, col))] = nextAlive ? 1 : 0;
        }
    }
}

// Удобная обёртка: возвращает поле после одного шага.
BitVector LifeEngine::step(const BitVector& field) const {
    BitVector next;
    stepInto(field, next);
    return next;
}

// Повторяет шаг нужное число раз.
BitVector LifeEngine::advance(const BitVector& field, int steps) const {
    if (steps < 0) {
        throw std::invalid_argument("Число шагов автомата не может быть отрицательным");
    }
    BitVector current = field;
    BitVector next;
    validate(current);
    for (int i = 0; i < steps; ++i) {
        stepInto(current, next);
        current.swap(next);
    }
    return current;
}

// Суммирует все единицы на поле.
int LifeEngine::countLive(const BitVector& field) const {
    validate(field);
    int live = 0;
    for (std::uint8_t cell : field) {
        live += cell;
    }
    return live;
}

// Две конфигурации равны, если совпадают все клетки.
bool LifeEngine::equals(const BitVector& a, const BitVector& b) const {
    validate(a);
    validate(b);
    return a == b;
}

// Если шаг ничего не меняет, конфигурация стационарна.
bool LifeEngine::isStationary(const BitVector& field) const {
    return equals(field, step(field));
}

// Печатает поле строками из символов '-' и 'X'.
std::string LifeEngine::toMatrix(const BitVector& field) const {
    validate(field);
    std::ostringstream out;
    for (int row = 0; row < height_; ++row) {
        for (int col = 0; col < width_; ++col) {
            out << (field[static_cast<std::size_t>(index(row, col))] ? 'X' : '-');
        }
        out << '\n';
    }
    return out.str();
}

// Записывает матрицу в текстовый файл.
void LifeEngine::saveMatrix(const std::string& path, const BitVector& field) const {
    std::ofstream file(path);
    if (!file) {
        throw std::invalid_argument("Не удалось записать файл матрицы: " + path);
    }
    file << toMatrix(field);
}

// Читает матрицу из файла и собирает битовый вектор.
BitVector LifeEngine::loadMatrix(const std::string& path) const {
    std::ifstream file(path);
    if (!file) {
        throw std::invalid_argument("Не удалось прочитать файл матрицы: " + path);
    }

    BitVector field;
    field.reserve(static_cast<std::size_t>(size()));
    std::string line;
    int rows = 0;
    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();  // на Windows в конце строки может быть \r
        }
        if (line.empty()) {
            continue;
        }
        if (static_cast<int>(line.size()) != width_) {
            throw std::invalid_argument("Ширина строки матрицы не совпадает с шириной поля");
        }
        for (char cell : line) {
            if (cell == 'X' || cell == 'x') {
                field.push_back(1);
            } else if (cell == '-') {
                field.push_back(0);
            } else {
                throw std::invalid_argument("Матрица должна состоять только из символов '-' и 'X'");
            }
        }
        ++rows;
    }
    if (rows != height_) {
        throw std::invalid_argument("Число строк матрицы не совпадает с высотой поля");
    }
    return field;
}
