/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_cleanup.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 00:45:18 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:39:14 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Map resource cleanup system.
 * Provides safe deallocation of map-related memory resources.
 * Implements systematic row-by-row cleanup of the 2D map grid,
 * resets map dimension and collectible counters to default values,
 * includes safety checks to prevent null pointer dereferences,
 * and ensures complete memory cleanup to prevent leaks.
 * Note: Contains two similar functions with slight implementation differences,
 * likely for different cleanup contexts or backward compatibility.
 */

void	cleanup_map(t_game *game)
{
	int	i;

	if (!game)
		return ;
	if (game->map.grid)
	{
		i = 0;
		while (i < game->map.height)
		{
			if (game->map.grid[i])
				free(game->map.grid[i]);
			i++;
		}
		free(game->map.grid);
		game->map.grid = NULL;
	}
	game->map.width = 0;
	game->map.height = 0;
	game->map.collectibles = 0;
}

void	free_map(t_game *game)
{
	int	y;

	if (!game || !game->map.grid)
		return ;
	y = 0;
	while (y < game->map.height)
	{
		free(game->map.grid[y]);
		game->map.grid[y] = NULL;
		y++;
	}
	free(game->map.grid);
	game->map.grid = NULL;
	game->map.width = 0;
	game->map.height = 0;
}
