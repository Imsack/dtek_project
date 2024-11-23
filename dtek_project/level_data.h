#pragma once

#include <math.h>
#include "fixed_point.h"

#define WALL_COUNT 10

struct player
{
	float x, y, z;
	float angle;
	float speed;
};

struct player player = { 0.0f, 1.0f, 1.0f, 0.1f, 0.01f };

struct wall
{
	float x1, z1, x2, z2;
	int texture_index;
	fixed texture_scaling;
};

struct wall walls[WALL_COUNT];

struct wall make_wall(float x1, float z1, float x2, float z2, int texture_index)
{
	const float wall_height = 1.5f;

	struct wall wall = { x1, z1, x2, z2, texture_index, f_to_fx(sqrtf((x2 - x1) * (x2 - x1) + (z2 - z1) * (z2 - z1)) / wall_height) };

	return wall;
}

void make_level()
{
	walls[0] = make_wall(-5.0f, 10.0f, 0.0f, 12.0f, 2);
	walls[1] = make_wall(0.0f, 12.0f, 5.0f, 10.0f, 2);
	walls[2] = make_wall(-5.0f, 5.0f, -5.0f, 10.0f, 2);
	walls[3] = make_wall(5.0f, 10.0f, 5.0f, 5.0f, 2);
	walls[4] = make_wall(-10.0f, 0.0f, -5.0f, 5.0f, 0);
	walls[5] = make_wall(5.0f, 5.0f, 10.0f, 0.0f, 1);
	walls[6] = make_wall(-5.0f, -5.0f, -10.0f, 0.0f, 0);
	walls[7] = make_wall(10.0f, 0.0f, 5.0f, -5.0f, 1);
	walls[8] = make_wall(0.0f, 0.0f, -5.0f, -5.0f, 0);
	walls[9] = make_wall(5.0f, -5.0f, 0.0f, 0.0f, 1);
}