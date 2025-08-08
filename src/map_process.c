/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_process.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 00:43:29 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:39:59 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Map parsing and processing system.
 * Handles the interpretation of map data from file to game structures.
 * Implements line-by-line map processing with consistent width validation,
 * identifies and processes special map tiles (collectibles, player start, exit),
 * maintains counters for game elements requiring tracking,
 * and stores critical position information for game initialization.
 * Ensures map integrity through dimension consistency checks.
 */

static void	process_tile(t_game *game, int x, int y)
{
	if (game->map.grid[y][x] == 'C' || game->map.grid[y][x] == 'G')
		game->map.collectibles++;
	else if (game->map.grid[y][x] == 'P')
	{
		game->map.player_start_x = x;
		game->map.player_start_y = y;
	}
	else if (game->map.grid[y][x] == 'E')
	{
		game->map.exit_x = x;
		game->map.exit_y = y;
	}
}

bool	process_map_line(t_game *game, char *line, int y)
{
	int	len;
	int	x;

	len = strlen(line);
	if (len > 0 && line[len - 1] == '\n')
		line[len - 1] = '\0';
	game->map.grid[y] = line;
	if (y == 0)
		game->map.width = strlen(game->map.grid[y]);
	else if ((int)strlen(game->map.grid[y]) != game->map.width)
		return (false);
	x = 0;
	while (x < game->map.width)
	{
		process_tile(game, x, y);
		x++;
	}
	return (true);
}
