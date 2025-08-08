/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup_text.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 03:25:47 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:02:20 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Game cleanup and resource management functions.
 * Handles the comprehensive deallocation of all game resources.
 * Manages cleanup for UI elements (screens, text), game elements
 * (coins, fire, traps, exit, fireballs), and core components
 * (walls, player sprites, map data).
 * Ensures proper memory management when exiting the game or changing levels.
 */

static void	cleanup_screens(t_game *game)
{
	if (game->screens.game_over)
	{
		mlx_delete_image(game->mlx, game->screens.game_over);
		game->screens.game_over = NULL;
	}
	if (game->background.image)
	{
		mlx_delete_image(game->mlx, game->background.image);
		game->background.image = NULL;
	}
	if (game->splash.image)
	{
		mlx_delete_image(game->mlx, game->splash.image);
		game->splash.image = NULL;
	}
}

void	cleanup_text(t_game *game)
{
	if (!game || !game->mlx)
		return ;
	if (game->score_display)
	{
		game->score_display->enabled = false;
		mlx_delete_image(game->mlx, game->score_display);
		game->score_display = NULL;
	}
}

void	cleanup_game(t_game *game)
{
	if (!game)
		return ;
	cleanup_coins(game);
	cleanup_fire(game);
	cleanup_traps(game);
	cleanup_exit(game);
	cleanup_fireball(game);
	cleanup_text(game);
	free_walls(game);
	free_player_sprites(game);
	free_map(game);
	cleanup_screens(game);
}
