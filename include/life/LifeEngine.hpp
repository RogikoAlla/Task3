#pragma once

#include "ga/Types.hpp"

#include <string>

class LifeEngine {
public:
    LifeEngine(int width = kFieldWidth, int height = kFieldHeight);

    int width() const { return width_; }
    int height() const { return height_; }
    int size() const { return width_ * height_; }

    int index(int row, int col) const;
    void validate(const BitVector& field) const;

    int countNeighbors(const BitVector& field, int row, int col) const;
    int countNeighborsUnchecked(const BitVector& field, int row, int col) const;
    BitVector step(const BitVector& field) const;
    void stepInto(const BitVector& src, BitVector& dst) const;
    BitVector advance(const BitVector& field, int steps) const;

    int countLive(const BitVector& field) const;
    bool equals(const BitVector& a, const BitVector& b) const;
    bool isStationary(const BitVector& field) const;

    std::string toMatrix(const BitVector& field) const;
    void saveMatrix(const std::string& path, const BitVector& field) const;
    BitVector loadMatrix(const std::string& path) const;

private:
    int width_;
    int height_;
};
