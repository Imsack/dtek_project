// PlayerMovement.c

#include "PlayerMovement.h"
#include "CL_collision.h"
#include <math.h>

#define PLAYER_RADIUS 1.0f
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

void InitializePlayer(struct Player* player, float startX, float startZ, float startAngle) {
    player->x = startX;
    player->z = startZ;
    player->angle = startAngle;
}

void UpdatePlayerPosition(struct Player* player, bool keyUp, bool keyDown, bool keyLeft, bool keyRight, struct Wall* walls, int numWalls) {
    float moveX = 0.0f, moveZ = 0.0f;

    // Calculate movement based on input keys
    if (keyUp && !keyDown) {
        moveX = cosf(player->angle) * 0.1f;
        moveZ = sinf(player->angle) * 0.1f;
    }
    else if (keyDown && !keyUp) {
        moveX = -cosf(player->angle) * 0.1f;
        moveZ = -sinf(player->angle) * 0.1f;
    }

    // Collision and sliding logic
    bool collided = false;
    for (int i = 0; i < numWalls; i++) {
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

    // Handle player rotation
    if (keyLeft && !keyRight) {
        player->angle -= 0.01f;
    }
    else if (keyRight && !keyLeft) {
        player->angle += 0.01f;
    }

    if (player->angle < 0) player->angle += 2 * M_PI;
    if (player->angle >= 2 * M_PI) player->angle -= 2 * M_PI;
}
