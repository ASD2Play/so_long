/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_collision_handler.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 13:01:33 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:16:45 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Level transition and map2 initialization system.
 * Manages the transition to the second level of the game.
 * Handles game state reset between levels, loads and initializes the new map,
 * sets up level-specific game components (player, coins, hazards, exit),
 * and ensures proper animation system continuation after transition.
 * Implements a structured approach to level progression with state preservation.
 */

void	reset_game_state_for_next_level(t_game *game)
{
	game->current_level = 2;
	game->coins_collected = 0;
	game->exit.is_active = false;
	game->exit.collision_detected = false;
	game->changing_level = true;
	game->needs_next_map = false;
	game->player.state = STATE_IDLE;
	game->player.is_moving = false;
	game->player.direction = RIGHT;
	game->player.last_update = mlx_get_time();
	game->fireball.fireball_count = 0;
	game->fireball.frame_current = 0;
	game->fireball.last_update = mlx_get_time();
}

bool	load_and_init_map2(t_game *game)
{
	if (!init_map(game, MAP2_PATH))
		return (false);
	if (!init_background(game, game->current_level))
		return (false);
	if (!init_walls(game))
		return (false);
	return (true);
}

bool	init_map2_components(t_game *game)
{
	if (!init_player(game))
		return (false);
	if (!init_coins(game, 2))
		return (false);
	init_fire(game);
	init_fireball(game);
	init_trap(game);
	if (!init_exit(game))
		return (false);
	game->player.is_moving = false;
	return (true);
}

void	update_animations_for_map2(t_game *game)
{
	update_player_animation(game);
	update_coin_animation(game);
	update_trap_animation(game);
	update_fire_animation(game);
	update_fireball_animation(game);
	update_exit_animation(game);
	game->changing_level = false;
}
