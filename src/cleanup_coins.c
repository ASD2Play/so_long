/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup_coins.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 03:26:35 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 11:59:57 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Coin cleanup functions.
 * Handles the proper deallocation of coin-related resources.
 * Manages the cleanup of coin textures, regular coin animation frames,
 * and gold coin animation frames to prevent memory leaks.
 * Resets coin state variables after cleanup.
 */

static void	cleanup_coin_textures(t_game *game);
static void	cleanup_coin_frames(t_game *game);
static void	cleanup_gold_coin_frames(t_game *game);

static void	cleanup_coin_textures(t_game *game)
{
	if (game->coin.texture)
	{
		mlx_delete_texture(game->coin.texture);
		game->coin.texture = NULL;
	}
	if (game->coin.gold_texture)
	{
		mlx_delete_texture(game->coin.gold_texture);
		game->coin.gold_texture = NULL;
	}
}

static void	cleanup_coin_frames(t_game *game)
{
	int	i;

	i = 0;
	while (i < COIN_FRAMES)
	{
		if (game->coin.images[i])
		{
			game->coin.images[i]->enabled = false;
			mlx_delete_image(game->mlx, game->coin.images[i]);
			game->coin.images[i] = NULL;
		}
		i++;
	}
}

static void	cleanup_gold_coin_frames(t_game *game)
{
	int	i;

	i = 0;
	while (i < COIN_FRAMES)
	{
		if (game->coin.gold_images[i])
		{
			game->coin.gold_images[i]->enabled = false;
			mlx_delete_image(game->mlx, game->coin.gold_images[i]);
			game->coin.gold_images[i] = NULL;
		}
		i++;
	}
}

void	cleanup_coins(t_game *game)
{
	if (!game)
		return ;
	cleanup_coin_textures(game);
	cleanup_coin_frames(game);
	cleanup_gold_coin_frames(game);
	game->coin.frame_current = 0;
	game->coin.coin_count = 0;
}
