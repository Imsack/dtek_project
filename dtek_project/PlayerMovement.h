#ifndef PLAYER_MOVEMENT_H
#define PLAYER_MOVEMENT_H

#include "CL_collision.h"  // Include any dependencies for Player structure

// Define the Player struct here
struct Player {
    float x;       // Player's X coordinate
    float z;       // Player's Z coordinate
    float angle;   // Player's angle in radians
};

// Function declarations
void InitializePlayer(struct Player* player, float startX, float startZ, float startAngle);
void UpdatePlayerPosition(struct Player* player, bool keyUp, bool keyDown, bool keyLeft, bool keyRight, struct Wall* walls, int numWalls);

#endif // PLAYER_MOVEMENT_H
