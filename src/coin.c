/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coin.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/23 11:38:32 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:08:49 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Coin resource initialization functions.
 * Handles the setup and preparation of coin-related game assets.
 * Manages coin state variables initialization, texture loading from files,
 * and creation of image buffers for animation frames.
 * Prepares both regular and gold coin variants with proper dimensions
 * extracted from sprite sheets.
 */

void	display_score(t_game *game);
void	update_hud(t_game *game);

void	init_coin_variables(t_game *game)
{
	int	i;

	game->coin.coin_count = 0;
	game->coin.frame_current = 0;
	game->coin.last_time = 0;
	i = 0;
	while (i < MAX_COINS)
	{
		game->coin.collected[i] = false;
		game->coin.is_gold[i] = false;
		game->coin.positions_x[i] = 0;
		game->coin.positions_y[i] = 0;
		i++;
	}
}

int	load_coin_textures(t_game *game)
{
	game->coin.texture = mlx_load_png("assets/images/coin.png");
	game->coin.gold_texture = mlx_load_png("assets/images/coin_gold.png");
	if (!game->coin.texture || !game->coin.gold_texture)
	{
		printf("Error loading coin textures\n");
		return (0);
	}
	return (1);
}

int	create_coin_images(t_game *game)
{
	int	frame_width;
	int	frame_height;
	int	frame;

	frame_width = game->coin.texture->width / COIN_FRAMES;
	frame_height = game->coin.texture->height;
	frame = 0;
	while (frame < COIN_FRAMES)
	{
		game->coin.images[frame] = mlx_new_image(game->mlx,
				frame_width, frame_height);
		game->coin.gold_images[frame] = mlx_new_image(game->mlx,
				frame_width, frame_height);
		if (!game->coin.images[frame] || !game->coin.gold_images[frame])
		{
			printf("Error creating coin images for frame %d\n", frame);
			return (0);
		}
		frame++;
	}
	return (1);
}
