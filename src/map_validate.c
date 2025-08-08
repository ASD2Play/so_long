/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_validate.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 00:44:23 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/24 13:58:04 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Map boundary and structure validation system.
 * Ensures map meets fundamental design requirements for gameplay.
 * Implements two critical validation checks:
 * 1. Dimension validation - verifies map size is within acceptable bounds
 *    (minimum 3x3, maximum defined by MAX_MAP constants) and properly allocated
 * 2. Wall integrity validation - ensures the map is 
 * completely enclosed by walls ('1')
 *    with thorough checking of all boundary positions 
 * top, bottom, left, right edges)
 * These validations are essential prerequisites for a playable map layout
 * and prevent gameplay issues related to boundary conditions.
 */

bool	validate_map_dimensions(t_game *game)
{
	return (game && game->map.grid
		&& game->map.width >= 3 && game->map.height >= 3
		&& game->map.width <= MAX_MAP_WIDTH
		&& game->map.height <= MAX_MAP_HEIGHT);
}

bool	validate_map_walls(t_game *game)
{
	int	x;
	int	y;

	x = 0;
	while (x < game->map.width)
	{
		if (game->map.grid[0][x] != '1'
			|| game->map.grid[game->map.height - 1][x] != '1')
			return (false);
		x++;
	}
	y = 0;
	while (y < game->map.height)
	{
		if (game->map.grid[y][0] != '1'
			|| game->map.grid[y][game->map.width - 1] != '1')
			return (false);
		y++;
	}
	return (true);
}
