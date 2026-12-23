#include "random.hpp"
#include <random>

float random()
{
    // Match Math.random()'s useful contract: a uniform value in [0, 1).
    // The previous logistic-map sequence was not a dependable PRNG and could
    // cluster or settle into a short repeating pattern.
    static std::mt19937 engine(std::random_device{}());
    static std::uniform_real_distribution<float> distribution(0.0f, 1.0f);
    return distribution(engine);
}
