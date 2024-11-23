#pragma once

#include "level_data.h"

// Define the CollisionResult structure here, before the function prototypes
struct CollisionResult {
    fixed distanceSquared;    // Squared distance to nearest point
    fixed nearestX;   // Nearest point X on the wall
    fixed nearestZ;   // Nearest point Z on the wall
};

// Function to calculate the dot product of two vectors
fixed dot(fixed ax, fixed az, fixed bx, fixed bz) {
    return fx_mul(ax, bx) + fx_mul(az, bz);
}

// Function to calculate squared distance to a wall (x1, z1) to (x2, z2)
struct CollisionResult lineCircleIntersect(fixed cx, fixed cz, struct wall wall) {
    // Vector for the wall (start to end)
    fixed wx = wall.x2 - wall.x1;
    fixed wz = wall.z2 - wall.z1;

    // Vector from the circle center to the wall start
    fixed dx = cx - wall.x1;
    fixed dz = cz - wall.z1;

    // Project the vector from circle to wall onto the wall's direction
    fixed proj = fx_div(dot(dx, dz, wx, wz), dot(wx, wz, wx, wz));

    // Find the closest point on the wall
    fixed closestX = wall.x1 + fx_mul(proj, wx);
    fixed closestZ = wall.z1 + fx_mul(proj, wz);

    
    // If the projected point is outside the wall segment, then the nearest point is the start or end point of the wall
    if (proj <= 0)
    {
        closestX = wall.x1;
        closestZ = wall.z1;
    }
    else if (proj >= (1 << FRACTIONAL_BITS))
    {
        closestX = wall.x2;
        closestZ = wall.z2;
    }

    // Calculate the distance from the circle center to the closest point
    fixed distSquared = fx_mul(cx - closestX, cx - closestX) + fx_mul(cz - closestZ, cz - closestZ);

    return (struct CollisionResult){ distSquared, closestX, closestZ };
}
