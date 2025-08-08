/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fireball_collision.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 11:11:55 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:25:44 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Fireball collision detection system.
 * Implements precise collision detection between player and fireball hazards.
 * Uses axis-aligned bounding box (AABB) collision detection with separate
 * x-axis and y-axis overlap checks for accurate hit detection.
 * Handles player death state transition upon collision, decrements lives,
 * updates HUD, and disables normal animation 
 * sprites to prepare for death sequence.
 * Includes safety checks to prevent redundant collision processing.
 */

static bool	check_x_collision(t_game *game, int index)
{
	int	player_left;
	int	player_right;
	int	fireball_left;
	int	fireball_right;

	player_left = game->player.x;
	player_right = game->player.x + PLAYER_WIDTH;
	fireball_left = game->fireball.positions_x[index];
	fireball_right = game->fireball.positions_x[index] + FIREBALL_SIZE;
	return (player_right > fireball_left && player_left < fireball_right);
}

static bool	check_y_collision(t_game *game, int index)
{
	int	player_top;
	int	player_bottom;
	int	fireball_top;
	int	fireball_bottom;

	player_top = game->player.y;
	player_bottom = game->player.y + PLAYER_HEIGHT;
	fireball_top = game->fireball.positions_y[index];
	fireball_bottom = game->fireball.positions_y[index] + FIREBALL_SIZE;
	return (player_bottom > fireball_top && player_top < fireball_bottom);
}

bool	is_player_colliding_with_fireball(t_game *game, int index)
{
	return (check_x_collision(game, index) && check_y_collision(game, index));
}

void	handle_fireball_collision(t_game *game)
{
	int	j;

	game->player.state = STATE_DIE;
	game->lives--;
	update_hud(game);
	game->player.death_timer = mlx_get_time();
	j = -1;
	while (++j < IDLE_FRAMES)
		if (game->player.idle[j])
			game->player.idle[j]->instances[0].enabled = false;
	j = -1;
	while (++j < RUN_FRAMES)
	{
		if (game->player.run_right[j])
			game->player.run_right[j]->instances[0].enabled = false;
		if (game->player.run_left[j])
			game->player.run_left[j]->instances[0].enabled = false;
	}
}

void	check_fireball_collision(t_game *game)
{
	int	i;

	if (!game || game->game_over || game->player.state == STATE_DIE)
		return ;
	i = -1;
	while (++i < game->fireball.fireball_count)
	{
		if (game->fireball.wall_delay_start[i] == 0)
		{
			if (is_player_colliding_with_fireball(game, i))
			{
				handle_fireball_collision(game);
				return ;
			}
		}
	}
}
