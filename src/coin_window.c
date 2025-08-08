/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coin_window.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 10:26:35 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:08:14 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Coin rendering and placement functions.
 * Manages the visual representation of coins in the game window.
 * Handles the selection of appropriate coin images (regular or gold),
 * adds coin animation frames to the rendering window,
 * and places coins on the map according to the level design.
 * Supports different coin types based on map
 *  character designations ('C' or 'G').
 */

static mlx_image_t	*get_coin_image(t_game *game, int frame, int index)
{
	if (game->coin.is_gold[index])
		return (game->coin.gold_images[frame]);
	return (game->coin.images[frame]);
}

int	add_coin_to_window(t_game *game, int index)
{
	int			frame;
	mlx_image_t	*img;
	int			instance;

	frame = 0;
	while (frame < COIN_FRAMES)
	{
		img = get_coin_image(game, frame, index);
		instance = mlx_image_to_window(game->mlx, img,
				game->coin.positions_x[index], game->coin.positions_y[index]);
		if (instance < 0)
		{
			printf("Error adding coin frame %d to window\n", frame);
			return (0);
		}
		img->instances[instance].enabled = (frame == 0);
		frame++;
	}
	return (1);
}

static int	add_coin_at_position(t_game *game, int x, int y, char type)
{
	if (game->coin.coin_count >= MAX_COINS)
	{
		printf("Error: maximum number of coins exceeded\n");
		return (0);
	}
	game->coin.positions_x[game->coin.coin_count] = x * TILE_SIZE;
	game->coin.positions_y[game->coin.coin_count] = y * TILE_SIZE;
	game->coin.is_gold[game->coin.coin_count] = (type == 'G');
	if (!add_coin_to_window(game, game->coin.coin_count))
		return (0);
	game->coin.coin_count++;
	return (1);
}

int	place_coins_on_map(t_game *game)
{
	int	x;
	int	y;

	y = 0;
	while (y < game->map.height)
	{
		x = 0;
		while (x < game->map.width)
		{
			if (game->map.grid[y][x] == 'C' || game->map.grid[y][x] == 'G')
			{
				if (!add_coin_at_position(game, x, y, game->map.grid[y][x]))
					return (0);
			}
			x++;
		}
		y++;
	}
	return (1);
}
