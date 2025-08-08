/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wall.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/23 12:22:34 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 13:06:43 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Wall texture loading and placement system.
 * Manages the visual resources for game environment boundaries.
 * Implements:
 * - Path management for multiple wall texture variants
 * - Resource loading with proper error handling
 * - Precise wall placement with tile-based positioning
 * - Z-index management for proper visual layering
 * - Instance tracking for multi-instance textures
 * 
 * Provides the core functionality for loading wall textures from
 * disk and placing them at appropriate positions in the game world.
 * The system supports multiple wall variants (up to MAX_WALL_TEXTURES)
 * with distinct visual appearances, allowing for varied and visually
 * interesting level boundaries. Each wall placement is tracked with
 * proper instance management and z-ordering to ensure consistent
 * visual presentation throughout the game environment.
 */

static int	get_wall_path(int index, char **path)
{
	static const char	*paths[MAX_WALL_TEXTURES] = {
		"assets/images/wall1.png",
		"assets/images/wall2.png",
		"assets/images/wall3.png",
		"assets/images/wall4.png"
	};

	if (index < 0 || index >= MAX_WALL_TEXTURES)
		return (0);
	*path = (char *)paths[index];
	return (1);
}

static int	load_wall_texture(t_game *game, int index)
{
	char	*path;

	if (!get_wall_path(index, &path))
		return (0);
	game->map.wall_textures[index] = mlx_load_png(path);
	if (!game->map.wall_textures[index])
		return (0);
	game->map.wall_images[index] = mlx_texture_to_image(game->mlx,
			game->map.wall_textures[index]);
	if (!game->map.wall_images[index])
	{
		mlx_delete_texture(game->map.wall_textures[index]);
		return (0);
	}
	return (1);
}

int	load_walls(t_game *game)
{
	int	i;

	if (!game || !game->mlx)
		return (0);
	i = 0;
	while (i < MAX_WALL_TEXTURES)
	{
		if (!load_wall_texture(game, i))
			return (0);
		i++;
	}
	return (1);
}

bool	place_wall(t_game *game, int x, int y, int wall_index)
{
	mlx_image_t	*wall;
	int			pos_x;
	int			pos_y;
	int			last_instance;

	wall = game->map.wall_images[wall_index];
	if (!wall)
		return (false);
	pos_x = x * TILE_SIZE;
	pos_y = y * TILE_SIZE;
	if (mlx_image_to_window(game->mlx, wall, pos_x, pos_y) < 0)
		return (false);
	last_instance = wall->count - 1;
	wall->instances[last_instance].z = WALL_Z;
	wall->enabled = true;
	return (true);
}
