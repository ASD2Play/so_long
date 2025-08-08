/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coin_map.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 12:10:17 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:06:32 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Coin initialization and placement system.
 * Handles the creation and positioning of collectible coins in the game world.
 * Manages coin initialization, texture loading, image creation,
 * and strategic placement on the game map based on level design.
 * Supports different coin types (regular and gold) with distinct values.
 */

int	add_coin_at_position(t_game *game, int x, int y, char type)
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

int	init_coins(t_game *game, int level)
{
	(void)level;
	if (!game || !game->map.grid || !game->mlx)
	{
		printf("Error: invalid parameters in init_coins\n");
		return (0);
	}
	init_coin_variables(game);
	if (!load_coin_textures(game))
		return (0);
	if (!create_coin_images(game))
		return (0);
	if (!fill_coin_image_pixels(game))
		return (0);
	if (!place_coins_on_map(game))
		return (0);
	printf("Initialized %d coins in total\n", game->coin.coin_count);
	return (1);
}
