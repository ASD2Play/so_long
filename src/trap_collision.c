/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   trap_collision.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 16:07:57 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:58:37 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Trap collision detection system.
 * Manages player interaction with hazardous game elements.
 * Implements:
 * - Precise bounding box calculation for player character
 * - Trap element boundary determination
 * - Axis-Aligned Bounding Box (AABB) collision detection
 * - Visibility-aware collision processing
 * - Game state validation before collision checks
 * 
 * Provides a robust collision detection system specifically for
 * trap/hazard elements, using efficient AABB collision detection
 * to determine when the player character overlaps with dangerous
 * game elements. The system respects game state (ignoring collisions
 * during death animations or game over states) and only processes
 * collisions with visible trap elements, triggering appropriate
 * death handling when collisions are detected.
 */

static int	get_player_bounds(t_game *game, int bounds[4])
{
	bounds[0] = game->player.x;
	bounds[1] = game->player.x + PLAYER_WIDTH;
	bounds[2] = game->player.y;
	bounds[3] = game->player.y + PLAYER_HEIGHT;
	return (1);
}

static int	get_trap_bounds(t_game *game, int i, int bounds[4])
{
	bounds[0] = game->trap.positions_x[i];
	bounds[1] = game->trap.positions_x[i] + TILE_SIZE;
	bounds[2] = game->trap.positions_y[i];
	bounds[3] = game->trap.positions_y[i] + TILE_SIZE;
	return (1);
}

static int	check_trap_bounds_collision(t_game *game, int i)
{
	int	p_bounds[4];
	int	t_bounds[4];

	get_player_bounds(game, p_bounds);
	get_trap_bounds(game, i, t_bounds);
	if (p_bounds[1] > t_bounds[0] && p_bounds[0] < t_bounds[1]
		&& p_bounds[3] > t_bounds[2] && p_bounds[2] < t_bounds[3])
		return (1);
	return (0);
}

void	check_trap_collision(t_game *game)
{
	int	i;

	if (!game || game->game_over)
		return ;
	if (game->player.state == STATE_DIE)
		return ;
	i = 0;
	while (i < game->trap.trap_count)
	{
		if (game->trap.is_visible && check_trap_bounds_collision(game, i))
		{
			handle_trap_collision(game);
			return ;
		}
		i++;
	}
}
