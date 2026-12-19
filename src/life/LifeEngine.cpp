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
