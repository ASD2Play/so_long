/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_load_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 11:46:55 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:50:47 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Player animation resource loading system.
 * Manages the initialization of all player animation sprites.
 * Implements:
 * - Systematic loading of idle animation frame sequences
 * - Directional running animation loading (left and right variants)
 * - Dynamic path construction for animation frame resources
 * - Proper texture loading, conversion to images, and window attachment
 * - Initial visibility state setting (disabled by default)
 * - Position calculation with appropriate offsets for visual alignment
 * 
 * Provides a comprehensive resource loading pipeline for player animations,
 * ensuring all animation frames are properly loaded, positioned, and
 * prepared for activation during gameplay. Includes proper error handling
 * and resource cleanup for failed loading operations.
 */

int	load_idle_frames(t_game *game)
{
	char			path[256];
	int				i;
	mlx_texture_t	*texture;

	i = 0;
	while (i < IDLE_FRAMES)
	{
		snprintf(path, sizeof(path), "%sidle%d.png", IDLE_PATH, i);
		texture = mlx_load_png(path);
		if (!texture)
			return (0);
		game->player.idle[i] = mlx_texture_to_image(game->mlx, texture);
		mlx_delete_texture(texture);
		if (!game->player.idle[i] || mlx_image_to_window(game->mlx,
				game->player.idle[i], game->player.x, game->player.y) < 0)
			return (0);
		game->player.idle[i]->instances[0].enabled = false;
		i++;
	}
	return (1);
}

int	load_run_frames_right(t_game *game, int start_x, int start_y)
{
	char			path[256];
	int				i;
	mlx_texture_t	*texture;

	i = 0;
	while (i < RUN_FRAMES)
	{
		snprintf(path, sizeof(path), "%srun%d_right.png", RUN_PATH, i);
		texture = mlx_load_png(path);
		if (!texture)
			return (0);
		game->player.run_right[i] = mlx_texture_to_image(game->mlx, texture);
		mlx_delete_texture(texture);
		if (!game->player.run_right[i])
			return (0);
		if (mlx_image_to_window(game->mlx, game->player.run_right[i],
				start_x, start_y) < 0)
			return (0);
		game->player.run_right[i]->instances[0].enabled = false;
		i++;
	}
	return (1);
}

int	load_run_frames_left(t_game *game, int start_x, int start_y)
{
	char			path[256];
	int				i;
	mlx_texture_t	*texture;

	i = 0;
	while (i < RUN_FRAMES)
	{
		snprintf(path, sizeof(path), "%srun%d_left.png", RUN_PATH, i);
		texture = mlx_load_png(path);
		if (!texture)
			return (0);
		game->player.run_left[i] = mlx_texture_to_image(game->mlx, texture);
		mlx_delete_texture(texture);
		if (!game->player.run_left[i])
			return (0);
		if (mlx_image_to_window(game->mlx, game->player.run_left[i],
				start_x, start_y) < 0)
			return (0);
		game->player.run_left[i]->instances[0].enabled = false;
		i++;
	}
	return (1);
}

int	load_run_frames(t_game *game)
{
	int	offset_x;
	int	start_x;
	int	start_y;

	offset_x = (PLAYER_WIDTH - TILE_SIZE) / 2;
	start_x = (game->map.player_start_x * TILE_SIZE) - offset_x;
	start_y = game->map.player_start_y * TILE_SIZE;
	if (!load_run_frames_right(game, start_x, start_y))
		return (0);
	if (!load_run_frames_left(game, start_x, start_y))
		return (0);
	return (1);
}
