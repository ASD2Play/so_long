/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/21 18:08:23 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:44:50 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Map initialization and loading system.
 * Manages the complete lifecycle of map data in the game.
 * Implements:
 * - Map counter initialization for tracking game elements
 * - Map file loading with comprehensive validation checks
 * - Level detection based on filename patterns
 * - Special handling for level transitions with state preservation
 * - Proper cleanup of previous map resources
 * 
 * Provides a structured approach to map management with
 * appropriate error handling and state initialization,
 * ensuring maps are valid, solvable, and properly configured
 * before gameplay begins on each level.
 */

bool	init_map(t_game *game, char *map_file)
{
	int	i;

	game->map.width = 0;
	game->map.height = 0;
	game->map.collectibles = 0;
	game->map.wall_count = 0;
	if (!read_map(game, map_file))
		return (false);
	if (game->current_level == 2 && game->exit.collision_detected)
	{
		i = 0;
		while (i < game->map.wall_count)
		{
			if (game->map.wall_images[i])
				game->map.wall_images[i]->enabled = false;
			i++;
		}
	}
	return (true);
}

void	init_map_counters(t_game *game)
{
	game->map.collectibles = 0;
	game->coins_collected = 0;
	game->map.width = 0;
	game->map.height = 0;
	game->map.player_start_x = -1;
	game->map.player_start_y = -1;
	game->map.exit_x = -1;
	game->map.exit_y = -1;
}

bool	load_map(t_game *game, const char *map_path)
{
	if (!game || !map_path)
		return (false);
	cleanup_map(game);
	if (!read_map(game, (char *)map_path))
		return (false);
	if (!validate_map(game))
		return (false);
	if (strstr(map_path, "map2.ber"))
		game->current_level = 2;
	else
		game->current_level = 1;
	return (true);
}
