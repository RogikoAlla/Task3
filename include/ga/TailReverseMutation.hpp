#pragma once

#include "ga/Mutation.hpp"

// M3: реверс хвоста битовой строки со случайного бита.
class TailReverseMutation : public Mutation {
public:
    void apply(BitVector& individual, double pmut, std::mt19937& rng) const override;
};
