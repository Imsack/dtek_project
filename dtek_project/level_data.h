#pragma once

#include <math.h>
#include "fixed_point.h"

#define WALL_COUNT 14

#define SPRITE_COUNT 2

struct player
{
	fixed x, y, z;
	int angle;
	fixed speed;
};

struct player player = { 0, (1 << FRACTIONAL_BITS), (1 << FRACTIONAL_BITS), 0, (1 << FRACTIONAL_BITS) / 100 };

struct wall
{
	fixed x1, z1, x2, z2;
	int texture_index;
	fixed t_x0, t_x1;
};

struct wall walls[WALL_COUNT];

struct wall make_wall(int x1, int z1, int x2, int z2, int texture_index, fixed t_x0, fixed t_x1)
{
	struct wall wall = { i_to_fx(x1), i_to_fx(z1), i_to_fx(x2), i_to_fx(z2), texture_index, t_x0, t_x1 };

	return wall;
}

struct wall make_thin_wall(fixed x1, fixed z1, fixed x2, fixed z2, int texture_index, fixed t_x0, fixed t_x1) // allows fractional coordinates
{
	struct wall wall = { x1, z1, x2, z2, texture_index, t_x0, t_x1 };

	return wall;
}

struct sprite
{
	fixed x, z; // Position in the world
	int texture_index; // Index to the sprite texture
};

struct sprite sprites[SPRITE_COUNT];

struct sprite add_sprite(int x, int z, int texture_index)
{
	struct sprite sprite = { i_to_fx(x), i_to_fx(z), texture_index };

	return sprite;
}

void make_level()
{
	walls[0] = make_wall(-5, 10, 0, 12, 1, fx(0, 1), fx(538, 100));
	walls[1] = make_wall(0, 12, 5, 10, 1, fx(0, 1), fx(538, 100));
	walls[2] = make_wall(-5, 5, -5, 10, 1, fx(0, 1), fx(5, 1));
	walls[3] = make_wall(5, 10, 5, 5, 1, fx(0, 1), fx(5, 1));
	walls[4] = make_wall(-10, 0, -5, 5, 0, fx(0, 1), fx(707, 100));
	walls[5] = make_wall(5, 5, 10, 0, 2, fx(0, 1), fx(707, 100));
	walls[6] = make_wall(-5, -5, -10, 0, 0, fx(0, 1), fx(707, 100));
	walls[7] = make_wall(10, 0, 5, -5, 2, fx(0, 1), fx(707, 100));
	walls[8] = make_wall(0, 0, -5, -5, 0, fx(0, 1), fx(707, 100));
	walls[9] = make_wall(5, -5, 0, 0, 2, fx(0, 1), fx(707, 100));

	walls[10] = make_thin_wall(fx(-3, 1), fx(80, 10), fx(3, 1), fx(80, 10), 2, fx(0, 1), fx(6, 1));
	walls[11] = make_thin_wall(fx(-3, 1), fx(82, 10), fx(-3, 1), fx(80, 10), 2, fx(2, 10), fx(4, 10));
	walls[12] = make_thin_wall(fx(3, 1), fx(82, 10), fx(-3, 1), fx(82, 10), 2, fx(0, 1), fx(6, 1));
	walls[13] = make_thin_wall(fx(3, 1), fx(80, 10), fx(3, 1), fx(82, 10), 2, fx(2, 10), fx(4, 10));

	sprites[0] = add_sprite(2, 5, 0);
	sprites[1] = add_sprite(2, 7, 1);
}