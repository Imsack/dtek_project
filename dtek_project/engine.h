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

void draw_walls(volatile char* vga_buffer, struct column* wall_data)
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


			volatile char* screen_ptr = vga_buffer + x;

			unsigned int start_address = screen_ptr;

			for (; (unsigned int)screen_ptr < start_address + start_y * WIDTH;)
			{
				*screen_ptr = 0x66;

				screen_ptr += WIDTH;
			}


			unsigned int texture_delta = (TEXTURE_WIDTH << fractional_bits) / (max_y - min_y);

			unsigned int texture_offset = wall_data[x].texture_offset * (TEXTURE_WIDTH << fractional_bits);

			unsigned int texture_y = (start_y - min_y) * texture_delta + texture_offset;

			unsigned int texel_height = ((max_y - min_y) << fractional_bits) / TEXTURE_WIDTH;

			unsigned int y = ((start_y - min_y) * texture_delta >> fractional_bits) * texel_height + texel_height + (min_y << fractional_bits);

			while (1)
			{
				unsigned int next_y = y >> fractional_bits;

				if (next_y > end_y)
				{
					next_y = end_y;
				}

				unsigned char texture_color = textures[texture_y >> fractional_bits];

				for (; (unsigned int)screen_ptr <= start_address + next_y * WIDTH;)
				{
					*screen_ptr = texture_color;

					texture_y += texture_delta;

					screen_ptr += WIDTH;
				}

				if (next_y >= end_y)
				{
					break;
				}

				y += texel_height;
			}


			for (; (unsigned int)screen_ptr < start_address + HEIGHT * WIDTH;)
			{
				*screen_ptr = 0x2E;

				screen_ptr += WIDTH;
			}
		}
	}
}

void draw_sprites(unsigned char* vga_buffer, struct column* wall_data, struct player player, struct sprite* sprites, fixed z_near)
{
	fixed cos = cos_degrees(player.angle);
	fixed sin = -sin_degrees(player.angle);

	struct sprite transformed_sprites[SPRITE_COUNT];

	for (int i = 0; i < SPRITE_COUNT; ++i)
	{
		transformed_sprites[i].texture_index = sprites[i].texture_index;

		fixed sprite_z = sprites[i].z - player.z;
		fixed sprite_x = sprites[i].x - player.x;

		transformed_sprites[i].x = fx_mul(sprite_x, cos) - fx_mul(sprite_z, sin);
		transformed_sprites[i].z = fx_mul(sprite_x, sin) + fx_mul(sprite_z, cos);
	}

	// Bubble sort transformed_sprites by transformed_z
	for (int i = 0; i < SPRITE_COUNT - 1; ++i)
	{
		for (int j = 0; j < SPRITE_COUNT - 1 - i; ++j)
		{
			if (transformed_sprites[j].z < transformed_sprites[j + 1].z)
			{
				// Swap sprites[j] and sprites[j + 1]
				struct sprite temp = transformed_sprites[j];
				transformed_sprites[j] = transformed_sprites[j + 1];
				transformed_sprites[j + 1] = temp;
			}
		}
	}

	for (int i = 0; i < SPRITE_COUNT; ++i)
	{
		struct sprite sprite = transformed_sprites[i];

		// Rotate sprite
		fixed transformed_x = sprite.x;
		fixed transformed_z = sprite.z;

		if (transformed_z <= z_near) continue; // Skip sprites behind the player

		// Project sprite onto the screen
		fixed height = fx_div((fixed)WIDTH << FRACTIONAL_BITS, transformed_z);
		int sprite_screen_x = fx_to_i(fx_div(transformed_x, transformed_z) * (WIDTH / 2)) + (WIDTH / 2);
		int sprite_size = fx_to_i(height); // Unified size calculation
		int sprite_half_size = sprite_size / 2;

		int sprite_min_y = (HEIGHT / 2) - fx_to_i(sprite_half_size * player.y);
		int sprite_max_y = sprite_min_y + sprite_size;
		int sprite_min_x = sprite_screen_x - sprite_half_size;
		int sprite_max_x = sprite_min_x + sprite_size;

		// Clip to screen bounds
		int sprite_start_y = sprite_min_y < 0 ? 0 : sprite_min_y;
		int sprite_end_y = sprite_max_y >= HEIGHT ? HEIGHT - 1 : sprite_max_y;
		int sprite_start_x = sprite_min_x < 0 ? 0 : sprite_min_x;
		int sprite_end_x = sprite_max_x >= WIDTH ? WIDTH : sprite_max_x;

		const int fractional_bits = 18;

		// Precompute texture step for efficient rendering
		int tex_step = (SPRITE_WIDTH << fractional_bits) / (sprite_max_y - sprite_min_y);

		int tex_x = ((sprite_start_x - sprite_min_x) << fractional_bits) / (sprite_max_x - sprite_min_x) * SPRITE_WIDTH;

		// Render sprite_data to vga_buffer
		for (int x = sprite_start_x; x < sprite_end_x; ++x)
		{
			volatile char* screen_ptr = vga_buffer + sprite_start_y * WIDTH + x;
			unsigned int start_address = vga_buffer + x;

			if (transformed_z < wall_data[x].z)
			{ // Check depth
				int tex_offset = ((tex_x >> fractional_bits) * SPRITE_WIDTH + (sprite.texture_index * SPRITE_WIDTH * SPRITE_WIDTH)) << fractional_bits;
				int texel_height = ((sprite_max_y - sprite_min_y) << fractional_bits) / SPRITE_WIDTH;
				int tex_y = (sprite_start_y - sprite_min_y) * tex_step + tex_offset;
				int y = ((sprite_start_y - sprite_min_y) * tex_step >> fractional_bits) * texel_height + texel_height + (sprite_min_y << fractional_bits);

				while (1)
				{
					int next_y = y >> fractional_bits;

					if (next_y > sprite_end_y)
						next_y = sprite_end_y;

					unsigned char tex_pixel = sprite_textures[tex_y >> fractional_bits];
					if (tex_pixel != 0)
					{
						for (; (unsigned int)screen_ptr <= start_address + next_y * WIDTH;)
						{
							*screen_ptr = tex_pixel;

							tex_y += tex_step;

							screen_ptr += WIDTH;
						}
					}
					else
					{
						for (; (unsigned int)screen_ptr <= start_address + next_y * WIDTH;)
						{
							tex_y += tex_step;

							screen_ptr += WIDTH;
						}
					}

					if (next_y >= sprite_end_y)
					{
						break;
					}

					y += texel_height;
				}
			}

			tex_x += tex_step;
		}
	}
}

void render(unsigned char* vga_buffer, struct player player, struct wall* walls, struct sprite* sprites)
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

	draw_sprites(vga_buffer, wall_data, player, sprites, z_near);
}