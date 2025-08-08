/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_validation_utils.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 13:10:15 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:42:54 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Map accessibility and player position utilities.
 * Provides essential functions for map traversal validation.
 * Implements:
 * 1. Player start position finder - 
 * locates the player's starting coordinates ('P')
 *    within the map grid with 
 * efficient grid traversal
 * 2. Map accessibility checker - verifies 
 * that no collectibles ('C') or exits ('E')
 *    remain in the grid after flood fill, confirming all critical elements
 *    are reachable from the player's starting position
 * These functions support path validation algorithms to ensure
 * maps are solvable before gameplay begins.
 */

t_point	find_player_start(char **grid, int height, int width)
{
	t_point	start;
	int		y;
	int		x;

	start.x = -1;
	start.y = -1;
	y = 0;
	while (y < height)
	{
		x = 0;
		while (x < width)
		{
			if (grid[y][x] == 'P')
			{
				start.x = x;
				start.y = y;
				return (start);
			}
			x++;
		}
		y++;
	}
	return (start);
}

bool	check_map_accessibility(char **grid, int height, int width)
{
	int	y;
	int	x;

	y = 0;
	while (y < height)
	{
		x = 0;
		while (x < width)
		{
			if (grid[y][x] == 'C' || grid[y][x] == 'E')
				return (false);
			x++;
		}
		y++;
	}
	return (true);
}
