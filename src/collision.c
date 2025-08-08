/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   collision.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/25 23:13:23 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:09:25 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Collision detection system.
 * Implements comprehensive collision checking between game elements.
 * Handles wall collisions with margin-based boundary checks,
 * detects interactions with hazards (fireballs, fire traps, standard traps),
 * and processes exit portal collisions when active.
 * Uses tile-based calculations with player hitbox
 *  adjustments for precise detection.
 */

static bool	is_wall(t_game *game, int x, int y)
{
	return (game->map.grid[y][x] == '1');
}

static bool	check_boundary(t_game *game, int *tiles)
{
	if (tiles[2] < 0 || tiles[3] >= game->map.width
		|| tiles[0] < 0 || tiles[1] >= game->map.height)
		return (true);
	return (false);
}

static bool	check_walls(t_game *game, int *tiles)
{
	if (is_wall(game, tiles[2], tiles[0])
		|| is_wall(game, tiles[3], tiles[0])
		|| is_wall(game, tiles[2], tiles[1])
		|| is_wall(game, tiles[3], tiles[1]))
		return (true);
	return (false);
}

bool	check_collision(t_game *game, int new_x, int new_y)
{
	int	tiles[4];
	int	margin;
	int	mid_x;
	int	mid_y;

	margin = 8;
	tiles[0] = (new_y + margin) / TILE_SIZE;
	tiles[1] = (new_y + PLAYER_HEIGHT - margin) / TILE_SIZE;
	tiles[2] = (new_x + margin) / TILE_SIZE;
	tiles[3] = (new_x + PLAYER_WIDTH - margin) / TILE_SIZE;
	if (check_boundary(game, tiles) || check_walls(game, tiles))
		return (true);
	mid_x = (new_x + PLAYER_WIDTH / 2) / TILE_SIZE;
	mid_y = (new_y + PLAYER_HEIGHT / 2) / TILE_SIZE;
	if (is_wall(game, mid_x, tiles[0]) || is_wall(game, mid_x, tiles[1])
		|| is_wall(game, tiles[2], mid_y) || is_wall(game, tiles[3], mid_y))
		return (true);
	if ((is_wall(game, tiles[2], tiles[0])
			&& is_wall(game, tiles[3], tiles[0]))
		|| (is_wall(game, tiles[2], tiles[1])
			&& is_wall(game, tiles[3], tiles[1])))
		return (true);
	return (false);
}

void	check_all_collisions(void *param)
{
	t_game	*game;

	game = param;
	if (!game || game->game_over)
		return ;
	if (game->player.state != STATE_DIE)
	{
		check_fireball_collision(game);
		check_fire_collision(game);
		check_trap_collision(game);
		if (game->exit.is_active)
			handle_exit_collision(game);
	}
}
