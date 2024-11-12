#pragma once

#include <math.h>

#define WIDTH 320
#define HEIGHT 200

#define TAU 6.283185307179586f

struct player
{
	float x, y, z;
	float angle;
	float speed;
};

struct wall
{
	float x1, z1, x2, z2;
	float t;
	unsigned char color;
};

struct column
{
	float column_height;
	int min_y;
	int max_y;
	int texture_offset;
};

struct wall walls[2] = { { -0.5f, 1.0f, 0.5f, 2.0f, 1.0f, 16 }, { -1.0f, 3.0f, 1.0f, 2.0f, 1.0f, 32 } };

unsigned char texture[32] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 };

void render(unsigned char* vga_buffer, struct player player)
{
	for (unsigned int i = 0; i < WIDTH * HEIGHT; ++i)
	{
		vga_buffer[i] = 100; // clear screen
	}


	struct column wall_data[WIDTH] = { { 0.0f, 0, 0, 0 } };

	// precompute these values
	float cos = cosf(-player.angle);
	float sin = sinf(-player.angle);

	const float z_near = 0.1f;

	for (unsigned int i = 0; i < 2; ++i)
	{
		struct wall wall = walls[i];

		wall.x1 -= player.x;
		wall.z1 -= player.z;

		wall.x2 -= player.x;
		wall.z2 -= player.z;

		float x1 = wall.x1 * cos - wall.z1 * sin;
		float z1 = wall.x1 * sin + wall.z1 * cos;

		float x2 = wall.x2 * cos - wall.z2 * sin;
		float z2 = wall.x2 * sin + wall.z2 * cos;

		
		if (z1 >= z_near || z2 >= z_near) // only draw the wall if it's facing the player
		{
			float clipped_x1 = x1;
			float clipped_z1 = z1;

			float clipped_x2 = x2;
			float clipped_z2 = z2;

			if (z1 < z_near) // clip (x1, z1)
			{
				float t = (z_near - z1) / (z2 - z1);

				clipped_x1 = x1 + t * (x2 - x1);
				clipped_z1 = z_near;
			}
			else if (z2 < z_near) // clip (x2, z2)
			{
				float t = (z_near - z1) / (z2 - z1);

				clipped_x2 = x1 + t * (x2 - x1);
				clipped_z2 = z_near;
			}


			int screen_x1 = (clipped_x1 / clipped_z1) * (WIDTH / 2) + (WIDTH / 2);
			int screen_x2 = (clipped_x2 / clipped_z2) * (WIDTH / 2) + (WIDTH / 2);

			int column_height1 = HEIGHT / clipped_z1;
			int column_height2 = HEIGHT / clipped_z2;

			if (screen_x1 <= screen_x2)
			{
				float dy = (float)(column_height2 - column_height1) / (screen_x2 - screen_x1);

				int min_x = screen_x1 < 0 ? 0 : screen_x1;
				int max_x = screen_x2 >= WIDTH ? WIDTH - 1 : screen_x2;


				float column_height = column_height1 + dy * (min_x - screen_x1);

				for (int x = min_x; x < max_x; ++x)
				{
					if (column_height > wall_data[x].column_height)
					{
						int min_y = (HEIGHT / 2) - column_height * 0.5f;
						int max_y = (HEIGHT / 2) + column_height * 0.5f;

						wall_data[x].column_height = column_height;
						wall_data[x].min_y = min_y;
						wall_data[x].max_y = max_y;
						wall_data[x].texture_offset = 0;
					}

					column_height += dy;
				}
			}
		}
	}

	for (int x = 0; x < WIDTH; ++x)
	{
		float column_height = wall_data[x].column_height;

		if (column_height != 0.0f)
		{
			int min_y = wall_data[x].min_y;
			int max_y = wall_data[x].max_y;

			int start_y = min_y < 0 ? 0 : min_y;
			int end_y = max_y >= HEIGHT ? HEIGHT - 1 : max_y;


			unsigned char* screen_ptr = vga_buffer + (start_y * WIDTH + x);

			unsigned int texture_offset = wall_data[x].texture_offset;


			unsigned int texture_delta = (32 << 16) / (max_y - min_y);

			unsigned int i = (start_y - min_y) * texture_delta + texture_offset;

			unsigned int start_address = (unsigned int)vga_buffer + x;

			for(; (unsigned int)screen_ptr < start_address + (end_y - (end_y - start_y) % 4) * WIDTH;)
			{
				*screen_ptr = texture[i >> 16];
				i += texture_delta;

				*(screen_ptr + WIDTH) = texture[i >> 16];
				i += texture_delta;

				*(screen_ptr + WIDTH * 2) = texture[i >> 16];
				i += texture_delta;

				*(screen_ptr + WIDTH * 3) = texture[i >> 16];
				i += texture_delta;

				screen_ptr += WIDTH * 4;
			}

			for(; (unsigned int)screen_ptr < start_address + end_y * WIDTH;)
			{
				*screen_ptr = texture[i >> 16];
				i += texture_delta;

				screen_ptr += WIDTH;
			}
		}
	}
}