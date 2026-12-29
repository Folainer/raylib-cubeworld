#include "blockBreaking.hpp"
#include <cmath>

void BlockBreaking::start(Vector2 blockPosition)
{
    if (!world.isSelectable(blockPosition))
    {
        cancel();
        return;
    }

    // Store the grid cell, so small cursor movement inside the same block
    // does not restart the timer.
    Vector2 blockCell = {
        floorf(blockPosition.x / Block::TILE_SIZE),
        floorf(blockPosition.y / Block::TILE_SIZE)
    };
    if (world.getBlock(blockCell) == BlockType::Air)
    {
        cancel();
        return;
    }

    if (!isBreakingProcess || target.x != blockCell.x || target.y != blockCell.y)
    {
        breakingProgress = 0.0f;
    }
    target = blockCell;
    isBreakingProcess = true;
}

void BlockBreaking::update(float deltaTime)
{
    if (!isBreakingProcess) return;

    if (deltaTime <= 0.0f) return;
    breakingProgress += deltaTime / breakingTime;

    if (breakingProgress > 1.0f)
    {
        breakingProgress = 1.0f;
    }
}

void BlockBreaking::cancel()
{
    isBreakingProcess = false;
    breakingProgress = 0.0f;
}

bool BlockBreaking::isBreaking() const
{
    return isBreakingProcess;
}

bool BlockBreaking::isFinished() const 
{
    return breakingProgress >= 1.0f;
}

float BlockBreaking::getProgress() const 
{
    return breakingProgress;
}
