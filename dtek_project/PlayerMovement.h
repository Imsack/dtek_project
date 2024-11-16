#pragma once

#include <math.h>
#include "CL_collision.h"  // Include any dependencies for Player structure
#include "level_data.h"

#define PLAYER_RADIUS 1.0f

void InitializePlayer(struct player* player, float startX, float startZ, float startAngle) {
    player->x = startX;
    player->z = startZ;
    player->angle = startAngle;
}

void UpdatePlayerPosition(float moveX, float moveZ, struct player* player, struct wall* walls) {
    // Collision and sliding logic
    bool collided = false;
    for (int i = 0; i < WALL_COUNT; i++) {
        struct CollisionResult result = lineCircleIntersect(player->x + moveX, player->z + moveZ, PLAYER_RADIUS, walls[i]);
        if (result.collided) {
            float wallDirX = walls[i].x2 - walls[i].x1;
            float wallDirZ = walls[i].z2 - walls[i].z1;
            float wallLength = sqrtf(wallDirX * wallDirX + wallDirZ * wallDirZ);
            wallDirX /= wallLength;
            wallDirZ /= wallLength;

            float orthoX = -wallDirZ;
            float orthoZ = wallDirX;

            moveX -= orthoX;
            moveZ -= orthoZ;

            player->x += moveX;
            player->z += moveZ;
            collided = true;
            break;
        }
    }

    if (!collided) {
        player->x += moveX;
        player->z += moveZ;
    }
}
