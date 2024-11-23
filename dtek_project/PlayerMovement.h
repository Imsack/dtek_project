#pragma once

#include <math.h>
#include "CL_collision.h"  // Include any dependencies for Player structure
#include "level_data.h"

#define PLAYER_RADIUS fx(3, 10)

void UpdatePlayerPosition(fixed moveX, fixed moveZ, struct player* player, struct wall* walls) {
    fixed totalAdjustmentX = 0;
    fixed totalAdjustmentZ = 0;

    for (int i = 0; i < WALL_COUNT; i++) {
        struct CollisionResult result = lineCircleIntersect(player->x + moveX, player->z + moveZ, walls[i]);
        if (result.distanceSquared < fx_mul(PLAYER_RADIUS, PLAYER_RADIUS)) {
            fixed nearestX = result.nearestX;
            fixed nearestZ = result.nearestZ;

            // Calculate distance to the wall
            fixed deltaX = player->x + moveX - nearestX;
            fixed deltaY = player->z + moveZ - nearestZ;
            fixed distSquared = result.distanceSquared;

            fixed distance = PLAYER_RADIUS; // first approximate guess of sqrt(distSquared)
            distance -= (distance / 2 - fx_div(distSquared, 2 * distance)); // newton iteration
            distance -= (distance / 2 - fx_div(distSquared, 2 * distance)); // newton iteration
            distance -= (distance / 2 - fx_div(distSquared, 2 * distance)); // newton iteration

            // Calculate overlap
            fixed overlap = PLAYER_RADIUS - distance;

            // Normalize vector pointing from nearest point to player
            fixed normalX = fx_div(deltaX, distance);
            fixed normalY = fx_div(deltaY, distance);

            // Accumulate adjustment
            totalAdjustmentX += fx_mul(normalX, overlap);
            totalAdjustmentZ += fx_mul(normalY, overlap);
        }
    }

    // Apply accumulated adjustments
    moveX += totalAdjustmentX;
    moveZ += totalAdjustmentZ;

    // Update position
    player->x += moveX;
    player->z += moveZ;
}
