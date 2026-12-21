#pragma once

#include "ga/Types.hpp"

#include <string>

// Движок клеточного автомата "Жизнь" на ограниченном поле.
class LifeEngine {
public:
    // Создаёт поле заданного размера. По умолчанию 50x50.
    LifeEngine(int width = kFieldWidth, int height = kFieldHeight);

    int width() const { return width_; }   // ширина поля
    int height() const { return height_; } // высота поля
    int size() const { return width_ * height_; }  // число клеток

    // Переводит координаты клетки в индекс битового вектора.
    int index(int row, int col) const;
    // Проверяет, что длина конфигурации совпадает с размером поля.
    void validate(const BitVector& field) const;

    // Считает живых соседей клетки. Клетки за краем считаются пустыми.
    int countNeighbors(const BitVector& field, int row, int col) const;
    // То же самое, но без проверки длины поля. Нужно для быстрого шага.
    int countNeighborsUnchecked(const BitVector& field, int row, int col) const;
    // Возвращает следующее состояние поля.
    BitVector step(const BitVector& field) const;
    // Пишет следующее состояние в уже существующий вектор.
    void stepInto(const BitVector& src, BitVector& dst) const;
    // Делает несколько шагов подряд и возвращает итоговое поле.
    BitVector advance(const BitVector& field, int steps) const;

    // Считает число живых клеток.
    int countLive(const BitVector& field) const;
    // Проверяет, совпадают ли две конфигурации.
    bool equals(const BitVector& a, const BitVector& b) const;
    // Конфигурация стационарна, если следующий шаг её не меняет.
    bool isStationary(const BitVector& field) const;

    // Превращает поле в текст: '-' пустая клетка, 'X' живая.
    std::string toMatrix(const BitVector& field) const;
    // Сохраняет матрицу в файл.
    void saveMatrix(const std::string& path, const BitVector& field) const;
    // Читает матрицу из файла.
    BitVector loadMatrix(const std::string& path) const;

private:
    int width_;
    int height_;
};
