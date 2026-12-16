#include "random.hpp"

float random()
{
    RANDOM_X = 3.8 * (1 - RANDOM_X) * RANDOM_X;
    return RANDOM_X;
}