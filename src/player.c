/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/21 10:18:27 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:54:29 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Player core functionality and state management system.
 * Handles fundamental player operations and state transitions.
 * Implements:
 * - Player initialization with default state values and animation loading
 * - Movement processing with collision detection and boundary checking
 * - Death state handling with appropriate visual and gameplay responses
 * - Position updating with proper sprite visibility management
 * - Move counter tracking for gameplay statistics
 * 
 * Provides the central player management system that coordinates
 * between input processing, collision detection, animation state,
 * and game state tracking. Ensures proper initialization of all
 * player-related resources and maintains consistent state transitions
 * throughout gameplay, including special handling for death events.
 */

int	init_player(t_game *game)
{
	game->player.x = game->map.player_start_x * TILE_SIZE;
	game->player.y = game->map.player_start_y * TILE_SIZE;
	game->player.frame = 0;
	game->player.state = STATE_IDLE;
	game->player.direction = RIGHT;
	game->player.is_moving = false;
	game->player.last_update = 0;
	if (!load_idle_frames(game))
		return (0);
	if (!load_run_frames(game))
		return (0);
	return (1);
}

void	move_player(t_game *game, int dx, int dy)
{
	int		new_x;
	int		new_y;
	bool	position_changed;

	if (game->player.state == STATE_DIE)
		return ;
	new_x = game->player.x + (dx * MOVE_SPEED);
	new_y = game->player.y + (dy * MOVE_SPEED);
	position_changed = false;
	if (!check_collision(game, new_x, new_y))
	{
		disable_player_sprites(game, &new_x, &new_y);
		position_changed = true;
		update_player_direction(game, dx);
	}
	update_player_animation_state(game, dx, dy);
	if (position_changed)
	{
		game->moves_count++;
		show_current_frame(game);
	}
	check_coin_collection(game);
	game->player.last_update = 0;
}

void	handle_player_death(t_game *game)
{
	if (game->player.state == STATE_DIE)
		return ;
	disable_player_animations(game);
	game->player.state = STATE_DIE;
	game->player.is_moving = false;
	update_hud(game);
	game->player.death_timer = mlx_get_time();
}
