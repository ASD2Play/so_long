/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   trap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/27 18:44:21 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 13:02:03 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Trap initialization and placement system.
 * Manages the creation and positioning of hazard elements.
 * Implements:
 * - Trap animation frame loading from sequential image files
 * - Map-based trap placement using 'T' character markers
 * - Instance management for multiple trap elements
 * - Initial visibility and animation state configuration
 * - Proper resource handling with texture cleanup
 * 
 * Provides the foundation for the trap/hazard system by loading
 * all necessary visual resources and placing trap instances at
 * designated positions throughout the game map. The system initializes
 * all trap-related timers and state variables, ensuring traps are
 * properly configured for their visibility cycling and animation
 * sequences before gameplay begins.
 */

static int	load_trap_frames(t_game *game)
{
	char			path[256];
	mlx_texture_t	*texture;
	int				i;

	i = 1;
	while (i <= TRAP_FRAMES)
	{
		snprintf(path, sizeof(path), "%s%d.png", TRAP_PATH, i);
		texture = mlx_load_png(path);
		if (!texture)
			return (0);
		game->trap.frames[i - 1] = mlx_texture_to_image(game->mlx, texture);
		mlx_delete_texture(texture);
		if (!game->trap.frames[i - 1])
			return (0);
		i++;
	}
	return (1);
}

static void	place_trap_instance(t_game *game, int x, int y)
{
	int	i;

	game->trap.positions_x[game->trap.trap_count] = x * TILE_SIZE;
	game->trap.positions_y[game->trap.trap_count] = y * TILE_SIZE;
	i = 0;
	while (i < TRAP_FRAMES)
	{
		mlx_image_to_window(game->mlx, game->trap.frames[i],
			x * TILE_SIZE, y * TILE_SIZE);
		game->trap.frames[i]->instances[game->trap.trap_count]
			.enabled = (i == 0);
		i++;
	}
	game->trap.trap_count++;
}

static void	place_traps(t_game *game)
{
	int	y;
	int	x;

	y = 0;
	while (y < game->map.height)
	{
		x = 0;
		while (x < game->map.width)
		{
			if (game->map.grid[y][x] == 'T')
				place_trap_instance(game, x, y);
			x++;
		}
		y++;
	}
}

int	init_trap(t_game *game)
{
	game->trap.frame_current = 0;
	game->trap.last_update = 0;
	game->trap.trap_count = 0;
	game->trap.is_active = 1;
	game->trap.cycle_timer = mlx_get_time();
	game->trap.is_visible = 1;
	if (!load_trap_frames(game))
		return (0);
	place_traps(game);
	return (1);
}
