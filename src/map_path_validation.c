/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_path_validation.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/24 13:54:51 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/30 11:09:48 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/**
 * Map path validation system.
 * Verifies that all collectibles and exit are reachable from player start.
 */

static void	free_map_copy_local(char **copy, int height)
{
	int	i;

	if (!copy)
		return ;
	i = 0;
	while (i < height)
	{
		if (copy[i])
			free(copy[i]);
		i++;
	}
	free(copy);
}

static void	flood_fill_recursive(char **grid, int x, int y, t_map_dims *dims)
{
	if (x < 0 || x >= dims->width || y < 0 || y >= dims->height)
		return ;
	if (grid[y][x] == '1' || grid[y][x] == 'V')
		return ;
	grid[y][x] = 'V';
	flood_fill_recursive(grid, x + 1, y, dims);
	flood_fill_recursive(grid, x - 1, y, dims);
	flood_fill_recursive(grid, x, y + 1, dims);
	flood_fill_recursive(grid, x, y - 1, dims);
}

static char	**create_map_copy(t_game *game)
{
	char	**copy;
	int		y;
	int		x;

	copy = malloc(sizeof(char *) * game->map.height);
	if (!copy)
		return (NULL);
	y = 0;
	while (y < game->map.height)
	{
		copy[y] = malloc(sizeof(char) * (game->map.width + 1));
		if (!copy[y])
			return (free_map_copy_local(copy, y), NULL);
		x = 0;
		while (x < game->map.width)
		{
			copy[y][x] = game->map.grid[y][x];
			x++;
		}
		copy[y][x] = '\0';
		y++;
	}
	return (copy);
}

static bool	check_accessibility(char **copy, t_game *game)
{
	int	y;
	int	x;

	y = 0;
	while (y < game->map.height)
	{
		x = 0;
		while (x < game->map.width)
		{
			if (copy[y][x] == 'C' || copy[y][x] == 'G' || copy[y][x] == 'E')
			{
				printf("Error\nMap has unreachable elements\n");
				return (false);
			}
			x++;
		}
		y++;
	}
	return (true);
}

bool	validate_map_accessibility(t_game *game)
{
	char		**copy;
	int			player_x;
	int			player_y;
	bool		result;
	t_map_dims	dims;

	copy = create_map_copy(game);
	if (!copy)
		return (false);
	player_x = game->player.x / TILE_SIZE;
	player_y = game->player.y / TILE_SIZE;
	dims.width = game->map.width;
	dims.height = game->map.height;
	flood_fill_recursive(copy, player_x, player_y, &dims);
	result = check_accessibility(copy, game);
	free_map_copy_local(copy, game->map.height);
	return (result);
}
