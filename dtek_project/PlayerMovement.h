#pragma once

#include <math.h>
#include "CL_collision.h"  // Include any dependencies for Player structure
#include "level_data.h"

#define PLAYER_RADIUS 0.3f

void InitializePlayer(struct player* player, float startX, float startZ, float startAngle) {
    player->x = startX;
    player->z = startZ;
    player->angle = startAngle;
}

void UpdatePlayerPosition(float moveX, float moveZ, struct player* player, struct wall* walls) {
    float totalAdjustmentX = 0.0f;
    float totalAdjustmentZ = 0.0f;

    for (int i = 0; i < WALL_COUNT; i++) {
        struct CollisionResult result = lineCircleIntersect(player->x + moveX, player->z + moveZ, PLAYER_RADIUS, walls[i]);
        if (result.collided) {
            float nearestX = result.nearestX;
            float nearestZ = result.nearestZ;

            // Calculate distance to the wall
            float deltaX = player->x + moveX - nearestX;
            float deltaY = player->z + moveZ - nearestZ;
            float distance = sqrtf(deltaX * deltaX + deltaY * deltaY);

            if (distance < PLAYER_RADIUS) {
                // Calculate overlap
                float overlap = PLAYER_RADIUS - distance;

                // Normalize vector pointing from nearest point to player
                float normalX = deltaX / distance;
                float normalY = deltaY / distance;

                // Accumulate adjustment
                totalAdjustmentX += normalX * overlap;
                totalAdjustmentZ += normalY * overlap;
            }
        }
    }

    // Apply accumulated adjustments
    moveX += totalAdjustmentX;
    moveZ += totalAdjustmentZ;

    // Update position
    player->x += moveX;
    player->z += moveZ;
}
