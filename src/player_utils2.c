/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_utils2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 11:47:49 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:53:43 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Extended player animation management system.
 * Completes the comprehensive sprite visibility control framework.
 * Implements:
 * - Segmented sprite disabling for efficient resource management
 * - Player position updating during visibility state changes
 * - Generalized animation frame loading for different animation types
 * - Specialized death animation sequence loading
 * - Far off-screen positioning (-9999,-9999) to ensure complete invisibility
 * 
 * Provides the remaining components of the player animation system,
 * completing the framework for managing all player visual states.
 * The modular design allows for efficient handling of different
 * animation types while maintaining consistent positioning and
 * visibility control across the entire animation system.
 */

void	disable_player_sprites_part2(t_game *game)
{
	int			i;
	uint32_t	j;
	mlx_image_t	*img;

	i = 0;
	while (i < RUN_FRAMES)
	{
		if (game->player.run_right[i])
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

void	disable_player_sprites_part3(t_game *game)
{
	int			i;
	uint32_t	j;
	mlx_image_t	*img;

	i = 0;
	while (i < RUN_FRAMES)
	{
		if (game->player.run_left[i])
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

void	disable_player_sprites(t_game *game, int *new_x, int *new_y)
{
	disable_player_sprites_part1(game);
	disable_player_sprites_part2(game);
	disable_player_sprites_part3(game);
	game->player.x = *new_x;
	game->player.y = *new_y;
}

int	load_animation_frames(t_game *game, mlx_image_t **frames,
		const char *base_path, int num_frames)
{
	return (load_frames_part1(game, frames, base_path, num_frames));
}

int	load_die_frames(t_game *game)
{
	return (load_animation_frames(game, game->player.die,
			"assets/player/dead", DIE_FRAMES));
}
