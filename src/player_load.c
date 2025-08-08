/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_load.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 11:46:13 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 14:26:13 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Animation frame loading utility system.
 * Provides a modular framework for sprite resource management.
 * Implements:
 * - Structured position calculation for consistent sprite placement
 * - Encapsulated texture loading and image conversion process
 * - Standardized window placement with z-index management
 * - Generalized frame loading pipeline for different animation types
 * - Dynamic path construction for resource files
 * 
 * Creates a reusable foundation for loading animation frame sequences
 * with proper error handling at each step of the process. This modular
 * approach improves code maintainability and reduces duplication across
 * different animation loading functions, while ensuring consistent
 * positioning, visibility settings, and z-ordering of sprite elements.
 */

static void	setup_frame_positions(t_game *game, int *offset_x,
		int *start_x, int *start_y)
{
	*offset_x = (PLAYER_WIDTH - TILE_SIZE) / 2;
	*start_x = (game->map.player_start_x * TILE_SIZE) - *offset_x;
	*start_y = game->map.player_start_y * TILE_SIZE;
}

static int	create_texture_image(t_game *game, mlx_image_t **frame, char *path)
{
	mlx_texture_t	*texture;

	texture = mlx_load_png(path);
	if (!texture)
		return (0);
	*frame = mlx_texture_to_image(game->mlx, texture);
	mlx_delete_texture(texture);
	if (!*frame)
		return (0);
	return (1);
}

static int	place_frame_in_window(t_game *game, mlx_image_t *frame,
		int start_x, int start_y)
{
	if (mlx_image_to_window(game->mlx, frame, start_x, start_y) < 0)
		return (0);
	frame->instances[0].enabled = false;
	frame->instances[0].z = PLAYER_Z;
	return (1);
}

int	load_frames_part1(t_game *game, mlx_image_t **frames,
		const char *base_path, int num_frames)
{
	int		positions[2];
	int		offset_x;
	int		i;
	char	path[100];

	setup_frame_positions(game, &offset_x, &positions[0], &positions[1]);
	i = 0;
	while (i < num_frames)
	{
		snprintf(path, sizeof(path), "%s%d.png", base_path, i);
		if (!create_texture_image(game, &frames[i], path))
			return (0);
		if (!place_frame_in_window(game, frames[i], positions[0], positions[1]))
			return (0);
		i++;
	}
	return (1);
}
