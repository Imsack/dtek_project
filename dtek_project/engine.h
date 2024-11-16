#pragma once

#include <math.h>
#include "level_data.h"
#include "texture_data.h"
#include "fixed_point.h"

#define WIDTH 320
#define HEIGHT 200

#define TAU 6.283185307179586f

struct column
{
	fixed column_height;
	int min_y;
	int max_y;
	int texture_offset;
};

void draw_walls(unsigned char* vga_buffer, struct column* wall_data)
{
	const unsigned int fractional_bits = 18;

	for (int x = 0; x < WIDTH; ++x)
	{
		fixed column_height = wall_data[x].column_height;

		if (column_height > 0)
		{
			int min_y = wall_data[x].min_y;
			int max_y = wall_data[x].max_y;

			int start_y = min_y < 0 ? 0 : min_y;
			int end_y = max_y >= HEIGHT ? HEIGHT - 1 : max_y;


			unsigned char* screen_ptr = vga_buffer + (start_y * WIDTH + x);

			unsigned int texture_offset = wall_data[x].texture_offset * (TEXTURE_WIDTH << fractional_bits);


			unsigned int texture_delta = (TEXTURE_WIDTH << fractional_bits) / (max_y - min_y);

			unsigned int i = (start_y - min_y) * texture_delta + texture_offset;

			unsigned int start_address = (unsigned int)vga_buffer + x;

			for (; (unsigned int)screen_ptr < start_address + (end_y - (end_y - start_y) % 4) * WIDTH;)
			{
				*screen_ptr = texture[i >> fractional_bits];
				i += texture_delta;

				*(screen_ptr + WIDTH) = texture[i >> fractional_bits];
				i += texture_delta;

				*(screen_ptr + WIDTH * 2) = texture[i >> fractional_bits];
				i += texture_delta;

				*(screen_ptr + WIDTH * 3) = texture[i >> fractional_bits];
				i += texture_delta;

				screen_ptr += WIDTH * 4;
			}

			for (; (unsigned int)screen_ptr < start_address + end_y * WIDTH;)
			{
				*screen_ptr = texture[i >> fractional_bits];
				i += texture_delta;

				screen_ptr += WIDTH;
			}
		}
	}
}

void render(unsigned char* vga_buffer, struct player player, struct wall* walls)
{
	for (unsigned int i = 0; i < (WIDTH * HEIGHT) / 8; ++i)
	{
		((unsigned int*)vga_buffer)[i] = 0x66666666; // clear screen
	}

	for (unsigned int i = (WIDTH * HEIGHT) / 8; i < (WIDTH * HEIGHT) / 4; ++i)
	{
		((unsigned int*)vga_buffer)[i] = 0x2E2E2E2E; // clear screen
	}

	struct column wall_data[WIDTH] = { { 0, 0, 0, 0 } };

	// precompute these values
	float cos = cosf(-player.angle);
	float sin = sinf(-player.angle);

	const float z_near = 0.1f;

	for (unsigned int i = 0; i < WALL_COUNT; ++i)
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


		if (z1 >= z_near || z2 >= z_near) // only draw the wall if it isn't behind the player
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

			if (screen_x1 < screen_x2)
			{
				int min_x = screen_x1 < 0 ? 0 : screen_x1;
				int max_x = screen_x2 >= WIDTH ? WIDTH - 1 : screen_x2;


				fixed column_height1 = (HEIGHT << FRACTIONAL_BITS) / clipped_z1;
				fixed column_height2 = (HEIGHT << FRACTIONAL_BITS) / clipped_z2;

				fixed height_increment = (column_height2 - column_height1) / (screen_x2 - screen_x1);

				fixed column_height = column_height1 + height_increment * (min_x - screen_x1);



				fixed min_y1 = (HEIGHT << FRACTIONAL_BITS) / 2 - (column_height1 / 2) * player.y;
				fixed min_y2 = (HEIGHT << FRACTIONAL_BITS) / 2 - (column_height2 / 2) * player.y;

				fixed y_increment = (min_y2 - min_y1) / (screen_x2 - screen_x1);

				fixed min_y = min_y1 + y_increment * (min_x - screen_x1);


				int texture_offset = wall.texture_index * TEXTURE_WIDTH;

				fixed t_x0 = f_to_fx(wall.texture_scaling * (clipped_x1 - x1) / ((x2 - x1) * clipped_z1));
				fixed t_x1 = f_to_fx(wall.texture_scaling * (clipped_x2 - x1) / ((x2 - x1) * clipped_z2));

				fixed t_increment = (t_x1 - t_x0) / (screen_x2 - screen_x1);

				fixed t = t_x0 + t_increment * (min_x - screen_x1);


				for (int x = min_x; x < max_x; ++x)
				{
					if (column_height > wall_data[x].column_height)
					{
						fixed z = (HEIGHT << FRACTIONAL_BITS) / (column_height >> FRACTIONAL_BITS);

						fixed texture_x = fx_mul(z, t);

						wall_data[x].column_height = column_height;
						wall_data[x].min_y = fx_to_i(min_y);
						wall_data[x].max_y = fx_to_i(min_y + column_height + column_height / 2);
						wall_data[x].texture_offset = texture_offset + fx_to_i(fx_frac(texture_x) * TEXTURE_WIDTH);
					}

					column_height += height_increment;
					min_y += y_increment;
					t += t_increment;
				}
			}
		}
	}
	
	draw_walls(vga_buffer, wall_data);
}