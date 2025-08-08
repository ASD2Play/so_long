/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_frames_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 11:45:18 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:48:47 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Comprehensive player frame visibility management system.
 * Ensures complete visual cleanup of all player animation elements.
 * Implements:
 * - Thorough instance-by-instance disabling of all animation frames
 * - Far offscreen positioning (-9999,-9999) to guarantee invisibility
 * - Segmented processing for better code organization and maintenance
 * - Complete coverage of all animation states (idle, run left, run right)
 * - Null-safety checks throughout the process
 * 
 * Provides a robust solution for completely hiding all player visual elements
 * when needed, such as during scene transitions, game over sequences,
 * or when preparing for a visual state reset. The segmented approach
 * allows for efficient processing of potentially large numbers of
 * animation instances.
 */

void	disable_all_player_frames_part1(t_game *game)
{
	int			i;
	uint32_t	j;
	mlx_image_t	*img;

	i = 0;
	while (i < IDLE_FRAMES)
	{
		if (game->player.idle[i] && game->player.idle[i]->instances)
		{
			img = game->player.idle[i];
			j = 0;
			while (j < img->count)
			{
				img->instances[j].enabled = false;
				img->instances[j].x = -9999;
				img->instances[j].y = -9999;
				j++;
			}
		}
		i++;
	}
}

void	disable_all_player_frames_part2(t_game *game)
{
	int			i;
	uint32_t	j;
	mlx_image_t	*img;

	i = 0;
	while (i < RUN_FRAMES)
	{
		if (game->player.run_right[i] && game->player.run_right[i]->instances)
		{
			img = game->player.run_right[i];
			j = 0;
			while (j < img->count)
			{
				img->instances[j].enabled = false;
				img->instances[j].x = -9999;
				img->instances[j].y = -9999;
				j++;
			}
		}
		i++;
	}
}

void	disable_all_player_frames_part3(t_game *game)
{
	int			i;
	uint32_t	j;
	mlx_image_t	*img;

	i = 0;
	while (i < RUN_FRAMES)
	{
		if (game->player.run_left[i] && game->player.run_left[i]->instances)
		{
			img = game->player.run_left[i];
			j = 0;
			while (j < img->count)
			{
				img->instances[j].enabled = false;
				img->instances[j].x = -9999;
				img->instances[j].y = -9999;
				j++;
			}
		}
		i++;
	}
}

void	disable_all_player_frames(t_game *game)
{
	disable_all_player_frames_part1(game);
	disable_all_player_frames_part2(game);
	disable_all_player_frames_part3(game);
}
