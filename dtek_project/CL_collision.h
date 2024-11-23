#pragma once

#include "level_data.h"

// Define the CollisionResult structure here, before the function prototypes
struct CollisionResult {
    bool collided;    // Whether a collision occurred
    float nearestX;   // Nearest point X on the wall
    float nearestZ;   // Nearest point Z on the wall
    // You can add more fields if necessary
};

// Function to calculate the dot product of two vectors
float dot(float ax, float az, float bx, float bz) {
    return ax * bx + az * bz;
}

// Function to check if a circle with center (px, pz) intersects with a wall (x1, z1) to (x2, z2)
struct CollisionResult lineCircleIntersect(float cx, float cz, float radius, struct wall wall) {
    struct CollisionResult result = { false, 0.0f, 0.0f };

    // Vector for the wall (start to end)
    float wx = wall.x2 - wall.x1;
    float wz = wall.z2 - wall.z1;

    // Vector from the circle center to the wall start
    float dx = cx - wall.x1;
    float dz = cz - wall.z1;

    // Project the vector from circle to wall onto the wall's direction
    float proj = dot(dx, dz, wx, wz) / dot(wx, wz, wx, wz);

    // Find the closest point on the wall
    float closestX = wall.x1 + proj * wx;
    float closestZ = wall.z1 + proj * wz;

    
    // If the projected point is outside the wall segment, then the nearest point is the start or end point of the wall
    if (proj < 0.0f)
    {
        closestX = wall.x1;
        closestZ = wall.z1;
    }
    else if (proj > 1.0f)
    {
        closestX = wall.x2;
        closestZ = wall.z2;
    }

    // Calculate the distance from the circle center to the closest point
    float dist = sqrtf((cx - closestX) * (cx - closestX) + (cz - closestZ) * (cz - closestZ));

    if (dist <= radius) {
        result.collided = true;
        result.nearestX = closestX;
        result.nearestZ = closestZ;
    }

    return result;
}
