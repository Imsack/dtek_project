#ifndef GAME_H
#define GAME_H

#include "CL_collision.h"

#define PLAYER_RADIUS 0.3f
#define FRAME_WIDTH 640
#define FRAME_HEIGHT 480

extern struct Wall walls[];
extern const int numWalls;

struct Player {
    float x;
    float z;
    float angle;
};

extern struct Player player;

void InitializeFrame();
void ClearFrame(uint32_t color);
void DrawPlayerDot();
void DrawWalls();
struct CollisionResult checkCollision(float newX, float newZ);

#endif // GAME_H

