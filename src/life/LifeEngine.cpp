#include "life/LifeEngine.hpp"

#include <stdexcept>

LifeEngine::LifeEngine(int width, int height) : width_(width), height_(height) {
    if (width_ <= 0 || height_ <= 0) {
        throw std::invalid_argument("Размер поля должен быть положительным");
    }
}

int LifeEngine::index(int row, int col) const {
    return row * width_ + col;
}

void LifeEngine::validate(const BitVector& field) const {
    if (static_cast<int>(field.size()) != size()) {
        throw std::invalid_argument("Длина конфигурации не совпадает с размером поля");
    }
}

int LifeEngine::countNeighbors(const BitVector& field, int row, int col) const {
    validate(field);
    int neighbors = 0;
    for (int dRow = -1; dRow <= 1; ++dRow) {
        const int nRow = row + dRow;
        if (nRow < 0 || nRow >= height_) {
            continue;
        }
        for (int dCol = -1; dCol <= 1; ++dCol) {
            if (dRow == 0 && dCol == 0) {
                continue;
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

void LifeEngine::stepInto(const BitVector& src, BitVector& dst) const {
    validate(src);
    dst.assign(static_cast<std::size_t>(size()), 0);
    for (int row = 0; row < height_; ++row) {
        for (int col = 0; col < width_; ++col) {
            const int neighbors = countNeighbors(src, row, col);
            const std::uint8_t alive = src[static_cast<std::size_t>(index(row, col))];
            const bool nextAlive = (neighbors == 3) || (alive != 0 && neighbors == 2);
            dst[static_cast<std::size_t>(index(row, col))] = nextAlive ? 1 : 0;
        }
    }
}

BitVector LifeEngine::step(const BitVector& field) const {
    BitVector next;
    stepInto(field, next);
    return next;
}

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

int LifeEngine::countLive(const BitVector& field) const {
    validate(field);
    int live = 0;
    for (std::uint8_t cell : field) {
        live += cell;
    }
    return live;
}

bool LifeEngine::equals(const BitVector& a, const BitVector& b) const {
    validate(a);
    validate(b);
    return a == b;
}

bool LifeEngine::isStationary(const BitVector& field) const {
    return equals(field, step(field));
}
