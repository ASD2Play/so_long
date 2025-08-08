/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fireball_position.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 11:10:44 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:26:16 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Fireball initialization and positioning system.
 * Manages the creation and movement of fireball hazards in the game world.
 * Handles initial placement based on map markers ('B'), calculates movement
 * boundaries by finding wall endpoints, manages animation frame visibility,
 * and implements position reset functionality for continuous fireball cycles.
 * Ensures proper z-index for rendering and maintains consistent frame state.
 */

void	init_fireball_position(t_game *game, int x, int y)
{
	int	start_x;
	int	end_x;
	int	i;

	start_x = x * TILE_SIZE;
	end_x = find_wall_end(game, x + 1, y);
	i = -1;
	while (++i < 9)
	{
		if (!add_fireball_frame_to_window(game, i, start_x, y * TILE_SIZE))
			continue ;
	}
	game->fireball.positions_x[game->fireball.fireball_count] = start_x;
	game->fireball.positions_y[game->fireball.fireball_count] = y * TILE_SIZE;
	game->fireball.start_x[game->fireball.fireball_count] = start_x;
	game->fireball.end_x[game->fireball.fireball_count] = end_x;
	game->fireball.fireball_count++;
}

int	find_and_init_fireballs(t_game *game)
{
	int	x;
	int	y;
	int	count;

	count = 0;
	y = -1;
	while (++y < game->map.height)
	{
		x = -1;
		while (++x < game->map.width)
		{
			if (game->map.grid[y][x] == 'B')
			{
				init_fireball_position(game, x, y);
				count++;
			}
		}
	}
	return (count);
}

void	update_fireball_frame(t_game *game, int index)
{
	int	f;
	int	current_frame;
	int	is_current;

	current_frame = game->fireball.frame_current;
	f = -1;
	while (++f < 9)
	{
		if (game->fireball.images[f] && game->fireball.images[f]->instances)
		{
			game->fireball.images[f]->enabled = true;
			is_current = (f == current_frame);
			game->fireball.images[f]->instances[index].enabled = is_current;
			game->fireball.images[f]->instances[index].z = FIREBALL_Z;
		}
	}
}

void	reset_fireball_position(t_game *game, int index)
{
	int	start_x;
	int	f;

	start_x = game->fireball.start_x[index];
	game->fireball.positions_x[index] = start_x;
	game->fireball.wall_delay_start[index] = 0;
	f = -1;
	while (++f < 9)
	{
		if (game->fireball.images[f] && game->fireball.images[f]->instances)
			game->fireball.images[f]->instances[index].x = start_x;
	}
	update_fireball_frame(game, index);
}
