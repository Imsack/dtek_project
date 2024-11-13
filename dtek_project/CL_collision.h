#ifndef CL_COLLISION_H
#define CL_COLLISION_H

#include <stdbool.h>

struct Wall {
    float x1, z1; // Start point of the wall
    float x2, z2; // End point of the wall
};

// Define the CollisionResult structure here, before the function prototypes
struct CollisionResult {
    bool collided;    // Whether a collision occurred
    float nearestX;   // Nearest point X on the wall
    float nearestZ;   // Nearest point Z on the wall
    // You can add more fields if necessary
};

float dot(float ax, float az, float bx, float bz);
struct CollisionResult lineCircleIntersect(float cx, float cz, float radius, struct Wall wall);

#endif // CL_COLLISION_H
