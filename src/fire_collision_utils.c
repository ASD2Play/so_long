/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fire_collision_utils.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 16:32:45 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:18:55 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Fire hazard collision detection system.
 * Implements bounding box collision detection between player and fire traps.
 * Calculates player and fire hazard boundaries, checks for intersections,
 * and triggers appropriate collision response when player contacts fire.
 * Includes safety checks to prevent redundant collision processing
 * during death animation or game over states.
 */

static int	get_player_bounds(t_game *game, int bounds[4])
{
	bounds[0] = game->player.x;
	bounds[1] = game->player.x + PLAYER_WIDTH;
	bounds[2] = game->player.y;
	bounds[3] = game->player.y + PLAYER_HEIGHT;
	return (1);
}

static int	get_fire_bounds(t_game *game, int i, int bounds[4])
{
	bounds[0] = game->fire.positions_x[i];
	bounds[1] = game->fire.positions_x[i] + FIRE_SIZE;
	bounds[2] = game->fire.positions_y[i];
	bounds[3] = game->fire.positions_y[i] + FIRE_SIZE;
	return (1);
}

static int	check_bounds_collision(int p_bounds[4], int f_bounds[4])
{
	if (p_bounds[1] > f_bounds[0] && p_bounds[0] < f_bounds[1]
		&& p_bounds[3] > f_bounds[2] && p_bounds[2] < f_bounds[3])
		return (1);
	return (0);
}

void	check_fire_collision(t_game *game)
{
	int	i;
	int	p_bounds[4];
	int	f_bounds[4];

	if (!game || game->game_over)
		return ;
	if (game->player.state == STATE_DIE)
		return ;
	get_player_bounds(game, p_bounds);
	i = 0;
	while (i < game->fire.fire_count)
	{
		if (game->fire.is_visible)
		{
			get_fire_bounds(game, i, f_bounds);
			if (check_bounds_collision(p_bounds, f_bounds))
			{
				handle_fire_collision(game);
				return ;
			}
		}
		i++;
	}
}
