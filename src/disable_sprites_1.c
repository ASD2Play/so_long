/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   disable_sprites_1.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 14:25:39 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:11:03 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Player sprite visibility management.
 * Handles the disabling and repositioning of player animation sprites.
 * Implements thorough instance cleanup for run animations (left and right)
 * and death animation sequences by disabling visibility and moving
 * instances off-screen to prevent rendering artifacts.
 * Ensures proper sprite state management during animation transitions.
 */

void	disable_player_run_sprites_1(t_game *game, int i, size_t j)
{
	if (game->player.run_right[i])
	{
		game->player.run_right[i]->enabled = false;
		if (game->player.run_right[i]->instances)
		{
			j = 0;
			while (j < game->player.run_right[i]->count)
			{
				game->player.run_right[i]->instances[j].enabled = false;
				game->player.run_right[i]->instances[j].x = -1000;
				game->player.run_right[i]->instances[j].y = -1000;
				j++;
			}
		}
	}
}

void	disable_player_run_sprites_2(t_game *game, int i, size_t j)
{
	if (game->player.run_left[i])
	{
		game->player.run_left[i]->enabled = false;
		if (game->player.run_left[i]->instances)
		{
			j = 0;
			while (j < game->player.run_left[i]->count)
			{
				game->player.run_left[i]->instances[j].enabled = false;
				game->player.run_left[i]->instances[j].x = -1000;
				game->player.run_left[i]->instances[j].y = -1000;
				j++;
			}
		}
	}
}

void	disable_player_run_sprites(t_game *game)
{
	int		i;
	size_t	j;

	i = 0;
	j = 0;
	while (i < RUN_FRAMES)
	{
		disable_player_run_sprites_1(game, i, j);
		disable_player_run_sprites_2(game, i, j);
		i++;
	}
}

void	disable_player_die_sprites(t_game *game)
{
	int		i;
	size_t	j;

	i = 0;
	while (i < DIE_FRAMES)
	{
		if (game->player.die[i])
		{
			game->player.die[i]->enabled = false;
			if (game->player.die[i]->instances)
			{
				j = 0;
				while (j < game->player.die[i]->count)
				{
					game->player.die[i]->instances[j].enabled = false;
					game->player.die[i]->instances[j].x = -1000;
					game->player.die[i]->instances[j].y = -1000;
					j++;
				}
			}
		}
		i++;
	}
}
