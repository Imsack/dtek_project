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
	uint8_t color;
};

struct column
{
	float half_height;
	int min_y;
	int max_y;
	int texture_offset;
};

struct wall walls[2] = { { -0.5f, 1.0f, 0.5f, 2.0f, 16 }, { -1.0f, 3.0f, 1.0f, 2.0f, 32 } };

void render(uint8_t* vga_buffer, struct player player)
{
	for (uint32_t i = 0; i < WIDTH * HEIGHT; ++i)
	{
		vga_buffer[i] = 0; // clear screen
	}


	struct column wall_data[WIDTH] = { { 0.0f, 0, 0, 0 } };

	// precompute these values
	float cos = cosf(-player.angle);
	float sin = sinf(-player.angle);

	const float z_near = 0.1f;

	for (uint32_t i = 0; i < 2; ++i)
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

			if (z2 < z_near) // clip (x2, z2)
			{
				float t = (z_near - z1) / (z2 - z1);

				clipped_x2 = x1 + t * (x2 - x1);
				clipped_z2 = z_near;
			}


			int screen_x1 = (clipped_x1 / clipped_z1) * (WIDTH / 2) + (WIDTH / 2);
			int screen_x2 = (clipped_x2 / clipped_z2) * (WIDTH / 2) + (WIDTH / 2);

			if (screen_x1 <= screen_x2)
			{
				float r = clipped_x1 / clipped_z1;

				float wall_width = sqrtf((x2 - x1) * (x2 - x1) + (z2 - z1) * (z2 - z1));


				int min_x = screen_x1 < 0 ? 0 : screen_x1;
				int max_x = screen_x2 >= WIDTH ? WIDTH - 1 : screen_x2;


				for (int x = min_x; x < max_x; ++x)
				{
					float denominator = (0.0f - r) * (z1 - z2) - (0.0f - 1.0f) * (x1 - x2);

					float t = ((0.0f - x1) * (z1 - z2) - (0.0f - z1) * (x1 - x2)) / denominator;
					float u = ((0.0f - r) * (0.0f - z1) - (0.0f - 1.0f) * (0.0f - x1)) / denominator;


					float px = t * r;
					float py = t;

					float half_height = (HEIGHT / 2) / py;

					int min_y = HEIGHT / 2 - half_height;
					int max_y = HEIGHT / 2 + half_height;


					if (half_height > wall_data[x].half_height)
					{
						wall_data[x].half_height = half_height;
						wall_data[x].min_y = min_y;
						wall_data[x].max_y = max_y;

						min_y = min_y < 0 ? 0 : min_y;
						max_y = max_y >= HEIGHT ? HEIGHT - 1 : max_y;

						for (int y = min_y; y < max_y; ++y)
						{
							vga_buffer[y * WIDTH + x] = wall.color;
						}
					}


					r += 1.0f / WIDTH;
				}
			}
		}
	}
}