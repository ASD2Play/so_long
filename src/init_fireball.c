/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_fireball.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/01 17:17:02 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:30:09 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Fireball hazard initialization system.
 * Manages the loading and setup of fireball animation frames and instances.
 * Implements sequential frame loading from sprite sheets, boundary detection
 * for movement limits, instance creation with proper z-index assignment,
 * and map-based placement of fireball hazards.
 * Includes robust error handling for resource loading failures
 * and efficient path construction for accessing animation assets.
 */

static bool	load_single_fireball_frame(t_game *game, int frame_num)
{
	char			path[256];
	mlx_texture_t	*texture;

	snprintf(path, sizeof(path), "%s%d.png", FIREBALL_PATH, frame_num);
	texture = mlx_load_png(path);
	if (!texture)
	{
		printf("Error: Failed to load texture: %s\n", path);
		return (false);
	}
	game->fireball.images[frame_num - 1] = mlx_texture_to_image(game->mlx,
			texture);
	mlx_delete_texture(texture);
	if (!game->fireball.images[frame_num - 1])
	{
		printf("Error: Failed to convert texture to image\n");
		return (false);
	}
	return (true);
}

static bool	load_fireball_frames(t_game *game)
{
	int	i;

	i = 0;
	while (++i <= 9)
	{
		if (!load_single_fireball_frame(game, i))
			return (false);
	}
	return (true);
}

int	find_wall_end(t_game *game, int start_x, int y)
{
	int	x;

	x = start_x;
	while (x < game->map.width && game->map.grid[y][x] != '1')
		x++;
	return ((x - 1) * TILE_SIZE);
}

bool	add_fireball_frame_to_window(t_game *game, int frame, int x, int y)
{
	int	result;

	if (!game->fireball.images[frame])
		return (false);
	result = mlx_image_to_window(game->mlx, game->fireball.images[frame],
			x, y);
	if (result < 0)
		return (false);
	game->fireball.images[frame]->enabled = true;
	game->fireball.images[frame]->instances[game->fireball.fireball_count]
		.enabled = (frame == 0);
	game->fireball.images[frame]->instances[game->fireball.fireball_count]
		.z = FIREBALL_Z;
	return (true);
}

int	init_fireball(t_game *game)
{
	int	i;

	game->fireball.frame_current = 0;
	game->fireball.last_update = mlx_get_time();
	game->fireball.fireball_count = 0;
	game->fireball.is_active = true;
	i = -1;
	while (++i < MAX_FIREBALLS)
		game->fireball.wall_delay_start[i] = 0;
	if (!load_fireball_frames(game))
		return (0);
	find_and_init_fireballs(game);
	return (1);
}
