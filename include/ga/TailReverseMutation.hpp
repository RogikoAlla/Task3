#pragma once

#include "ga/Mutation.hpp"

class TailReverseMutation : public Mutation {
public:
    void apply(BitVector& individual, double pmut, std::mt19937& rng) const override;
};
