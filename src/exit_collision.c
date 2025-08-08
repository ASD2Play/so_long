/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_collision.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 13:00:32 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:17:47 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Exit collision detection and game completion functions.
 * Handles precise collision detection between player and exit portal.
 * Implements center-point distance calculation for accurate exit interaction,
 * manages game completion sequence when final level is finished,
 * and provides specialized cleanup for smooth level transitions.
 * Ensures proper resource management during critical game state changes.
 */

bool	is_player_at_exit(t_game *game)
{
	int	player_center_x;
	int	player_center_y;
	int	exit_center_x;
	int	exit_center_y;
	int	collision_distance;

	player_center_x = game->player.x + PLAYER_WIDTH / 2;
	player_center_y = game->player.y + PLAYER_HEIGHT / 2;
	exit_center_x = game->exit.x + TILE_SIZE / 2;
	exit_center_y = game->exit.y + TILE_SIZE / 2;
	collision_distance = TILE_SIZE / 2;
	if (abs(player_center_x - exit_center_x) < collision_distance
		&& abs(player_center_y - exit_center_y) < collision_distance)
		return (true);
	return (false);
}

void	handle_map2_completion(t_game *game)
{
	disable_player_sprites_simple(game);
	game->game_over = true;
	disable_game_elements(game);
	load_game_over_screen(game);
}

void	clean_fireballs_for_transition(t_game *game)
{
	int			i;
	uint32_t	j;

	i = 0;
	while (i < MAX_FIREBALLS)
	{
		if (game->fireball.images[i])
		{
			game->fireball.images[i]->enabled = false;
			j = 0;
			while (j < game->fireball.images[i]->count)
			{
				game->fireball.images[i]->instances[j].enabled = false;
				game->fireball.images[i]->instances[j].x = -5000;
				game->fireball.images[i]->instances[j].y = -5000;
				j++;
			}
			mlx_delete_image(game->mlx, game->fireball.images[i]);
			game->fireball.images[i] = NULL;
		}
		i++;
	}
	game->fireball.fireball_count = 0;
}
