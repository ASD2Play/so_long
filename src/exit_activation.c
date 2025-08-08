/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_activation.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/29 00:41:15 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:15:24 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Exit portal activation system.
 * Manages the state and visibility of the level exit portal.
 * Controls the activation of the exit when all collectibles are gathered,
 * handles the deactivation when conditions are not met,
 * and manages animation frame visibility during state changes.
 * Implements conditional progression mechanics 
 * based on player collection status.
 */

static void	activate_exit(t_game *game)
{
	int	i;

	if (!game->exit.is_active)
	{
		game->exit.is_active = true;
		game->exit.frame_current = 0;
		game->exit.last_time = mlx_get_time();
		i = 0;
		while (i < EXIT_FRAMES)
		{
			if (game->exit.images[i])
				game->exit.images[i]->instances[0].enabled = false;
			i++;
		}
		if (game->exit.images[0])
		{
			game->exit.images[0]->instances[0].enabled = true;
		}
	}
}

static void	deactivate_exit(t_game *game)
{
	int	i;

	if (game->exit.is_active)
	{
		game->exit.is_active = false;
		i = 0;
		while (i < EXIT_FRAMES)
		{
			if (game->exit.images[i])
				game->exit.images[i]->instances[0].enabled = false;
			i++;
		}
	}
}

void	handle_exit_activation(t_game *game)
{
	if (!game || !game->mlx)
		return ;
	if (game->coins_collected >= game->map.collectibles)
		activate_exit(game);
	else
		deactivate_exit(game);
}
