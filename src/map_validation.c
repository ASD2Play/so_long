/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_validation.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/23 10:24:00 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:43:39 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Map path validation system using flood fill algorithm.
 * Ensures all game objectives are reachable from the player's starting position.
 * Implements:
 * - Recursive flood fill algorithm to mark all accessible tiles
 * - Safe map duplication to preserve the original map during validation
 * - Comprehensive memory management for temporary validation structures
 * - Four-directional traversal (up, down, left, right) for path finding
 * 
 * The validation process creates a temporary copy of the map,
 * marks all reachable positions with 'V' starting from player position,
 * then verifies no collectibles or exits remain unmarked,
 * ensuring the map is solvable before gameplay begins.
 */

static void	flood_fill(char **grid, int x, int y, t_map_dims dims)
{
	const int	dx[4] = {1, -1, 0, 0};
	const int	dy[4] = {0, 0, 1, -1};
	int			i;

	if (x < 0 || y < 0 || x >= dims.width || y >= dims.height
		|| grid[y][x] == '1' || grid[y][x] == 'V')
		return ;
	grid[y][x] = 'V';
	i = 0;
	while (i < 4)
	{
		flood_fill(grid, x + dx[i], y + dy[i], dims);
		i++;
	}
}

static char	**create_map_copy(t_map *map)
{
	char	**copy;
	int		i;

	copy = malloc(map->height * sizeof(char *));
	if (!copy)
		return (NULL);
	i = 0;
	while (i < map->height)
	{
		copy[i] = strdup(map->grid[i]);
		if (!copy[i])
		{
			while (--i >= 0)
				free(copy[i]);
			free(copy);
			return (NULL);
		}
		i++;
	}
	return (copy);
}

void	free_map_copy(char **copy, int height)
{
	int	i;

	i = 0;
	while (i < height)
		free(copy[i++]);
	free(copy);
}

bool	handle_invalid_start(char **copy, int height)
{
	free_map_copy(copy, height);
	return (false);
}

bool	is_path_valid(t_map *map)
{
	char		**copy;
	t_point		start;
	t_map_dims	dims;
	bool		valid;

	copy = create_map_copy(map);
	if (!copy)
		return (false);
	start = find_player_start(copy, map->height, map->width);
	if (start.x == -1 || start.y == -1)
		return (handle_invalid_start(copy, map->height));
	dims.width = map->width;
	dims.height = map->height;
	flood_fill(copy, start.x, start.y, dims);
	valid = check_map_accessibility(copy, map->height, map->width);
	free_map_copy(copy, map->height);
	return (valid);
}
