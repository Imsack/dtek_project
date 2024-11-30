#pragma once

#include "level_data.h"
#include "texture_data.h"
#include "fixed_point.h"

#define WIDTH 320
#define HEIGHT 240

#define MAX_DEPTH 1000

struct column
{
	fixed z;
	int min_y;
	int max_y;
	int texture_offset;
};

void draw_walls(unsigned char* vga_buffer, struct column* wall_data)
{
	const unsigned int fractional_bits = 18;

	for (int x = 0; x < WIDTH; ++x)
	{
		int min_y = wall_data[x].min_y;
		int max_y = wall_data[x].max_y;

		if (max_y > min_y)
		{
			int start_y = min_y < 0 ? 0 : min_y;
			int end_y = max_y >= HEIGHT ? HEIGHT : max_y;


			unsigned char* screen_ptr = vga_buffer + x;

			unsigned int start_address = screen_ptr;

			for (; (unsigned int)screen_ptr < start_address + start_y * WIDTH;)
			{
				*screen_ptr = 0x66;

				screen_ptr += WIDTH;
			}


			unsigned int texture_offset = wall_data[x].texture_offset * (TEXTURE_WIDTH << fractional_bits);

			unsigned int texture_delta = (TEXTURE_WIDTH << fractional_bits) / (max_y - min_y);

			unsigned int texture_y = (start_y - min_y) * texture_delta + texture_offset;

			for (; (unsigned int)screen_ptr < start_address + (end_y - (end_y - start_y) % 4) * WIDTH;)
			{
				*screen_ptr = texture[texture_y >> fractional_bits];
				texture_y += texture_delta;

				*(screen_ptr + WIDTH) = texture[texture_y >> fractional_bits];
				texture_y += texture_delta;

				*(screen_ptr + WIDTH * 2) = texture[texture_y >> fractional_bits];
				texture_y += texture_delta;

				*(screen_ptr + WIDTH * 3) = texture[texture_y >> fractional_bits];
				texture_y += texture_delta;

				screen_ptr += WIDTH * 4;
			}

			for (; (unsigned int)screen_ptr <= start_address + end_y * WIDTH;)
			{
				*screen_ptr = texture[texture_y >> fractional_bits];
				texture_y += texture_delta;

				screen_ptr += WIDTH;
			}


			for (; (unsigned int)screen_ptr < start_address + HEIGHT * WIDTH;)
			{
				*screen_ptr = 0x2E;

				screen_ptr += WIDTH;
			}
		}
	}
}

void render(unsigned char* vga_buffer, struct player player, struct wall* walls)
{
	struct column wall_data[WIDTH];

	for (unsigned int x = 0; x < WIDTH; ++x)
	{
		wall_data[x].z = (fixed)MAX_DEPTH << FRACTIONAL_BITS;
		wall_data[x].max_y = 0;
		wall_data[x].min_y = 0;
		wall_data[x].texture_offset = 0;
	}

	// precompute these values
	fixed cos = cos_degrees(player.angle);
	fixed sin = -sin_degrees(player.angle);

	fixed z_near = fx(1, 10);

	for (unsigned int i = 0; i < WALL_COUNT; ++i)
	{
		struct wall wall = walls[i];

		wall.x1 -= player.x;
		wall.z1 -= player.z;

		wall.x2 -= player.x;
		wall.z2 -= player.z;

		fixed x1 = fx_mul(wall.x1, cos) - fx_mul(wall.z1, sin);
		fixed z1 = fx_mul(wall.x1, sin) + fx_mul(wall.z1, cos);

		fixed x2 = fx_mul(wall.x2, cos) - fx_mul(wall.z2, sin);
		fixed z2 = fx_mul(wall.x2, sin) + fx_mul(wall.z2, cos);


		if (z1 >= z_near || z2 >= z_near) // only draw the wall if it isn't behind the player
		{
			fixed clipped_x1 = x1;
			fixed clipped_z1 = z1;

			fixed clipped_x2 = x2;
			fixed clipped_z2 = z2;

			if (z1 < z_near) // clip (x1, z1)
			{
				fixed t = fx_div(z_near - z1, z2 - z1);

				clipped_x1 = x1 + fx_mul(t, x2 - x1);
				clipped_z1 = z_near;
			}
			else if (z2 < z_near) // clip (x2, z2)
			{
				fixed t = fx_div(z_near - z1, z2 - z1);

				clipped_x2 = x1 + fx_mul(t, x2 - x1);
				clipped_z2 = z_near;
			}


			int screen_x1 = fx_to_i(fx_div(clipped_x1, clipped_z1) * (WIDTH / 2)) + (WIDTH / 2);
			int screen_x2 = fx_to_i(fx_div(clipped_x2, clipped_z2) * (WIDTH / 2)) + (WIDTH / 2);

			if (screen_x1 < screen_x2)
			{
				int min_x = screen_x1 < 0 ? 0 : screen_x1;
				int max_x = screen_x2 >= WIDTH ? WIDTH : screen_x2;


				fixed column_height1 = fx_div((fixed)(WIDTH / 2) << FRACTIONAL_BITS, clipped_z1);
				fixed column_height2 = fx_div((fixed)(WIDTH / 2) << FRACTIONAL_BITS, clipped_z2);

				fixed height_increment = fx_div(column_height2 - column_height1, i_to_fx(screen_x2 - screen_x1));

				fixed column_height = column_height1 + height_increment * (min_x - screen_x1);


				fixed min_y1 = ((fixed)(HEIGHT / 2) << FRACTIONAL_BITS) - fx_mul(column_height1 / 2, player.y);
				fixed min_y2 = ((fixed)(HEIGHT / 2) << FRACTIONAL_BITS) - fx_mul(column_height2 / 2, player.y);

				fixed y_increment = fx_div(min_y2 - min_y1, i_to_fx(screen_x2 - screen_x1));

				fixed min_y = min_y1 + y_increment * (min_x - screen_x1);


				int texture_offset = wall.texture_index * TEXTURE_WIDTH;

				fixed t_x0 = fx_div(fx_mul(wall.t_x1 - wall.t_x0, clipped_x1 - x1), fx_mul(x2 - x1, clipped_z1));
				fixed t_x1 = fx_div(fx_mul(wall.t_x1 - wall.t_x0, clipped_x2 - x1), fx_mul(x2 - x1, clipped_z2));

				fixed t_increment = fx_div(t_x1 - t_x0, i_to_fx(screen_x2 - screen_x1));

				fixed t = t_x0 + t_increment * (min_x - screen_x1);

				for (int x = min_x; x < max_x; ++x)
				{
					fixed reciprocal_height = INT32_MAX / (int)(column_height >> (2 * FRACTIONAL_BITS - 32));

					fixed z = reciprocal_height * WIDTH;

					if (z < wall_data[x].z)
					{
						fixed texture_x = fx_mul(z, t) + wall.t_x0;

						wall_data[x].z = z;
						wall_data[x].min_y = fx_to_i(min_y);
						wall_data[x].max_y = fx_to_i(min_y + column_height);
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