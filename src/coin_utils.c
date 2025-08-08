/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coin_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 03:41:03 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:07:30 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Coin texture processing functions.
 * Handles the pixel-level manipulation of coin sprite sheets.
 * Implements detailed pixel copying from source textures 
 * to individual animation frames
 * for both regular and gold coins. Manages the extraction
 *  of frame data from sprite sheets
 * by calculating precise pixel coordinates and 
 * properly handling RGBA color channels.
 */

static void	copy_regular_pixel(t_game *game, int frame, int *coords, int src_x)
{
	int	y;
	int	x;
	int	c;
	int	frame_width;

	y = coords[0];
	x = coords[1];
	c = coords[2];
	frame_width = game->coin.texture->width / COIN_FRAMES;
	game->coin.images[frame]->pixels[(y * frame_width + x) * 4 + c]
		= game->coin.texture->pixels[(y * game->coin.texture->width + src_x)
		* 4 + c];
}

static void	copy_gold_pixel(t_game *game, int frame, int *coords, int src_x)
{
	int	y;
	int	x;
	int	c;
	int	frame_width;

	y = coords[0];
	x = coords[1];
	c = coords[2];
	frame_width = game->coin.texture->width / COIN_FRAMES;
	game->coin.gold_images[frame]->pixels[(y * frame_width + x) * 4 + c]
		= game->coin.gold_texture->pixels[(y * game->coin.gold_texture->width
			+ src_x) * 4 + c];
}

static void	copy_pixel_data(t_game *game, int frame, int frame_width,
		int *coords)
{
	int	src_x;

	src_x = coords[1] + (frame * frame_width);
	copy_regular_pixel(game, frame, coords, src_x);
	copy_gold_pixel(game, frame, coords, src_x);
}

static int	fill_coin_pixels_helper(t_game *game, int frame, int frame_width)
{
	int	coords[3];
	int	frame_height;

	frame_height = game->coin.texture->height;
	coords[0] = 0;
	while (coords[0] < frame_height)
	{
		coords[1] = 0;
		while (coords[1] < frame_width)
		{
			coords[2] = 0;
			while (coords[2] < 4)
			{
				copy_pixel_data(game, frame, frame_width, coords);
				coords[2]++;
			}
			coords[1]++;
		}
		coords[0]++;
	}
	return (1);
}

int	fill_coin_image_pixels(t_game *game)
{
	int	frame_width;
	int	frame;

	frame_width = game->coin.texture->width / COIN_FRAMES;
	frame = 0;
	while (frame < COIN_FRAMES)
	{
		if (!fill_coin_pixels_helper(game, frame, frame_width))
			return (0);
		frame++;
	}
	return (1);
}
