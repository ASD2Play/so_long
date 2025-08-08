/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_cleanup.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 11:48:16 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:46:49 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Player sprite resource management system.
 * Handles the safe deallocation of player animation resources.
 * Implements:
 * - Systematic cleanup of idle animation frame sprites
 * - Directional running animation resource deallocation (left/right)
 * - Death animation sequence cleanup
 * - Comprehensive sprite disabling before deletion
 * - Null pointer safety checks throughout the process
 * 
 * Provides a structured approach to resource management,
 * ensuring all player-related graphical assets are properly
 * disabled and freed from memory to prevent leaks during
 * level transitions, game restarts, or application termination.
 */

void	free_player_sprites_idle(t_game *game)
{
	int	i;

	i = 0;
	while (i < IDLE_FRAMES)
	{
		if (game->player.idle[i])
		{
			game->player.idle[i]->enabled = false;
			mlx_delete_image(game->mlx, game->player.idle[i]);
			game->player.idle[i] = NULL;
		}
		i++;
	}
}

void	free_player_sprites_run(t_game *game)
{
	int	i;

	i = 0;
	while (i < RUN_FRAMES)
	{
		if (game->player.run_right[i])
		{
			game->player.run_right[i]->enabled = false;
			mlx_delete_image(game->mlx, game->player.run_right[i]);
			game->player.run_right[i] = NULL;
		}
		if (game->player.run_left[i])
		{
			game->player.run_left[i]->enabled = false;
			mlx_delete_image(game->mlx, game->player.run_left[i]);
			game->player.run_left[i] = NULL;
		}
		i++;
	}
}

void	free_player_sprites_die(t_game *game)
{
	int	i;

	i = 0;
	while (i < DIE_FRAMES)
	{
		if (game->player.die[i])
		{
			game->player.die[i]->enabled = false;
			mlx_delete_image(game->mlx, game->player.die[i]);
			game->player.die[i] = NULL;
		}
		i++;
	}
}

void	free_player_sprites(t_game *game)
{
	if (!game || !game->mlx)
		return ;
	free_player_sprites_idle(game);
	free_player_sprites_run(game);
	free_player_sprites_die(game);
}
