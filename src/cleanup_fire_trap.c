/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup_fire_trap.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 03:26:17 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:00:46 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Game element cleanup functions.
 * Handles resource deallocation for hazards and exit portal.
 * Manages the cleanup of fire traps, standard traps, and exit portal
 * animations to prevent memory leaks when changing levels or exiting the game.
 * Resets state variables for each element after cleanup.
 */

void	cleanup_fire(t_game *game)
{
	int	i;

	if (!game)
		return ;
	if (game->fire.texture)
		mlx_delete_texture(game->fire.texture);
	i = 0;
	while (i < game->fire.fire_count)
	{
		if (game->fire.images[i])
			game->fire.images[i]->enabled = false;
		i++;
	}
	game->fire.texture = NULL;
	game->fire.frame_current = 0;
	game->fire.fire_count = 0;
}

void	cleanup_traps(t_game *game)
{
	int	i;

	if (!game)
		return ;
	i = 0;
	while (i < TRAP_FRAMES)
	{
		if (game->trap.frames[i])
		{
			game->trap.frames[i]->enabled = false;
			game->trap.frames[i] = NULL;
		}
		i++;
	}
	game->trap.frame_current = 0;
	game->trap.trap_count = 0;
}

void	cleanup_exit(t_game *game)
{
	int	i;

	if (!game)
		return ;
	i = 0;
	while (i < EXIT_FRAMES)
	{
		if (game->exit.images[i])
		{
			game->exit.images[i]->enabled = false;
			mlx_delete_image(game->mlx, game->exit.images[i]);
			game->exit.images[i] = NULL;
		}
		i++;
	}
}
