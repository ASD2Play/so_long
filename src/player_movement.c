/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_movement.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 13:00:22 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:52:26 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Player movement and input processing system.
 * Manages keyboard input translation to player movement.
 * Implements:
 * - Multi-directional movement with both WASD and arrow key support
 * - Frame rate independent movement with time-based throttling
 * - State-aware movement processing that respects player death and game states
 * - Smooth transitions between running and idle states
 * - Comprehensive game state validation before processing movement
 * 
 * Provides a responsive yet controlled player movement system that
 * properly handles input conflicts, maintains appropriate animation
 * state transitions, and respects game state conditions that should
 * prevent movement (death, level changes, game over). The time-based
 * throttling ensures consistent movement speed regardless of frame rate.
 */

void	update_player_state(t_game *game, int dx, int dy)
{
	if (game->player.state == STATE_DIE)
		return ;
	move_player(game, dx, dy);
}

static void	check_movement_keys(t_game *game, int *dx, int *dy)
{
	if (mlx_is_key_down(game->mlx, MLX_KEY_W)
		|| mlx_is_key_down(game->mlx, MLX_KEY_UP))
		*dy = -1;
	if (mlx_is_key_down(game->mlx, MLX_KEY_S)
		|| mlx_is_key_down(game->mlx, MLX_KEY_DOWN))
		*dy = 1;
	if (mlx_is_key_down(game->mlx, MLX_KEY_A)
		|| mlx_is_key_down(game->mlx, MLX_KEY_LEFT))
		*dx = -1;
	if (mlx_is_key_down(game->mlx, MLX_KEY_D)
		|| mlx_is_key_down(game->mlx, MLX_KEY_RIGHT))
		*dx = 1;
}

static void	handle_player_movement(t_game *game, int dx, int dy)
{
	if (dx != 0 || dy != 0)
	{
		update_player_state(game, dx, dy);
	}
	else if (game->player.state == STATE_RUNNING)
	{
		game->player.state = STATE_IDLE;
		game->player.is_moving = false;
		game->player.last_update = 0;
	}
}

void	handle_movement(void *param)
{
	t_game			*game;
	double			current_time;
	int				dx;
	int				dy;
	static double	last_move = 0;

	game = param;
	current_time = mlx_get_time();
	if (!game || game->game_over || game->player.state == STATE_DIE
		|| game->changing_level || game->needs_next_map || !game->game_started)
		return ;
	if (current_time - last_move < 0.010)
		return ;
	dx = 0;
	dy = 0;
	check_movement_keys(game, &dx, &dy);
	handle_player_movement(game, dx, dy);
	if (dx != 0 || dy != 0)
		last_move = current_time;
}

void	update_game_state(t_game *game)
{
	if (!game)
		return ;
	handle_movement(game);
	if (game->player.state == STATE_DIE)
	{
		handle_player_death(game);
		return ;
	}
}
