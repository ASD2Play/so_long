/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_read.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alaindias <alaindias@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 00:43:54 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/25 12:03:33 by alaindias        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Map file loading and validation system.
 * Manages the complete process of reading map data from files.
 * Implements safe memory allocation for the map grid structure,
 * processes map file line-by-line with proper error handling,
 * maintains file descriptor management for clean resource usage,
 * and ensures map validity through comprehensive validation checks.
 * Provides structured approach to map loading with appropriate
 * cleanup on failure conditions.
 */

static bool	allocate_grid(t_game *game, int fd)
{
	game->map.grid = malloc(sizeof(char *) * MAX_MAP_HEIGHT);
	if (!game->map.grid)
	{
		close(fd);
		return (false);
	}
	return (true);
}

static bool	process_lines(t_game *game, int fd)
{
	char	*line;
	int		y;

	y = 0;
	line = get_next_line(fd);
	while (line && y < MAX_MAP_HEIGHT)
	{
		if (!process_map_line(game, line, y))
		{
			free(line);
			close(fd);
			free_map(game);
			return (false);
		}
		y++;
		line = get_next_line(fd);
	}
	if (line)
		free(line);
	game->map.height = y;
	return (true);
}

bool	read_map(t_game *game, char *file)
{
	int	fd;

	init_map_counters(game);
	if (!file)
		return (false);
	fd = open(file, O_RDONLY);
	if (fd < 0)
		return (false);
	if (!allocate_grid(game, fd))
		return (false);
	if (!process_lines(game, fd))
		return (false);
	close(fd);
	return (validate_map(game));
}
