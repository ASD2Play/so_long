/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wall_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 14:45:38 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 13:06:04 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Wall rendering and management system.
 * Handles the visual representation of map boundaries and obstacles.
 * Implements:
 * - Character-based wall type identification ('1'-'4')
 * - Row-by-row wall processing for efficient rendering
 * - Comprehensive resource management with proper cleanup
 * - Conditional rendering based on game state
 * - Memory initialization with safe zeroing
 * 
 * Provides a complete wall management system that translates
 * map character data into visual wall elements with appropriate
 * textures. The system includes proper initialization, rendering,
 * and cleanup phases to ensure walls are correctly displayed
 * throughout gameplay while preventing memory leaks during
 * level transitions or game termination.
 */

static bool	process_wall_tile(t_game *game, int x, int y)
{
	char	wall_char;
	int		wall_index;

	wall_char = game->map.grid[y][x];
	if (wall_char >= '1' && wall_char <= '4')
	{
		wall_index = wall_char - '1';
		if (!place_wall(game, x, y, wall_index))
			return (false);
	}
	return (true);
}

static bool	process_wall_row(t_game *game, int y)
{
	int	x;

	x = 0;
	while (x < game->map.width)
	{
		if (!process_wall_tile(game, x, y))
			return (false);
		x++;
	}
	return (true);
}

bool	render_walls(t_game *game)
{
	int	y;

	if (!game || !game->mlx || !game->map.grid)
		return (false);
	if (game->current_level == 2 && game->exit.collision_detected)
		return (true);
	y = 0;
	while (y < game->map.height)
	{
		if (!process_wall_row(game, y))
			return (false);
		y++;
	}
	return (true);
}

void	free_walls(t_game *game)
{
	int	i;

	i = 0;
	while (i < MAX_WALL_TEXTURES)
	{
		if (game->map.wall_images[i])
		{
			game->map.wall_images[i]->enabled = false;
			mlx_delete_image(game->mlx, game->map.wall_images[i]);
			game->map.wall_images[i] = NULL;
		}
		if (game->map.wall_textures[i])
		{
			mlx_delete_texture(game->map.wall_textures[i]);
			game->map.wall_textures[i] = NULL;
		}
		i++;
	}
}

int	init_walls(t_game *game)
{
	if (!game || !game->mlx || !game->map.grid)
		return (0);
	memset(game->map.wall_images, 0,
		sizeof(mlx_image_t *) * MAX_WALL_TEXTURES);
	memset(game->map.wall_textures, 0,
		sizeof(mlx_texture_t *) * MAX_WALL_TEXTURES);
	if (!load_walls(game) || !render_walls(game))
		return (0);
	return (1);
}
