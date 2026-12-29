#ifndef BLOCK__BREAKING_HPP
#define BLOCK__BREAKING_HPP

#include "raylib.h"
#include "../core/global.hpp"

class BlockBreaking
{
    private:
    Vector2 target;
    bool isBreakingProcess = false;

    float breakingProgress = 0.0f;
    float breakingTime = 2.0f;

    public:
    void start(Vector2 blockPosition);
    void update(float deltaTime);
    void cancel();

    bool isBreaking() const;
    bool isFinished() const;
    float getProgress() const;
};

#endif