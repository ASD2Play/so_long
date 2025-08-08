/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_validate_content.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 00:44:55 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/24 13:57:04 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

static bool	check_inner_tile(t_game *game, int x, int y, int *counts)
{
	char	tile;

	tile = game->map.grid[y][x];
	if (tile == 'P')
	{
		counts[0]++;
		game->player.x = x * TILE_SIZE;
		game->player.y = y * TILE_SIZE;
	}
	else if (tile == 'E')
		counts[1]++;
	else if (tile == 'C' || tile == 'G')
		counts[2]++;
	else if (!strchr("01TFB", tile))
		return (false);
	return (true);
}

static bool	check_inner_tiles(t_game *game, int *counts)
{
	int	y;
	int	x;

	y = 1;
	while (y < game->map.height - 1)
	{
		x = 1;
		while (x < game->map.width - 1)
		{
			if (!check_inner_tile(game, x, y, counts))
				return (false);
			x++;
		}
		y++;
	}
	return (true);
}

static bool	validate_elements(int *counts)
{
	if (counts[0] != 1)
	{
		if (counts[0] == 0)
			printf("Error\nNo player found in map\n");
		else
			printf("Error\nMultiple players found in map\n");
		return (false);
	}
	if (counts[1] != 1)
	{
		if (counts[1] == 0)
			printf("Error\nNo exit found in map\n");
		else
			printf("Error\nMultiple exits found in map\n");
		return (false);
	}
	if (counts[2] < 1)
	{
		printf("Error\nNo collectibles found in map\n");
		return (false);
	}
	return (true);
}

bool	validate_map(t_game *game)
{
	int	counts[3];

	counts[0] = 0;
	counts[1] = 0;
	counts[2] = 0;
	if (!validate_map_dimensions(game))
	{
		printf("Error\nInvalid map dimensions\n");
		return (false);
	}
	if (!validate_map_walls(game))
	{
		printf("Error\nMap is not surrounded by walls\n");
		return (false);
	}
	if (!check_inner_tiles(game, counts))
	{
		printf("Error\nInvalid character in map\n");
		return (false);
	}
	if (!validate_elements(counts))
		return (false);
	if (!validate_map_accessibility(game))
		return (false);
	return (true);
}
