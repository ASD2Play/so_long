/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   update_game.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/28 01:10:06 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/24 12:59:17 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Game update and animation coordination system.
 * Manages the central game loop and animation synchronization.
 * Implements:
 * - Comprehensive animation updates for all game elements
 * - Collision detection integration in the main game loop
 * - Movement processing based on current game state
 * - Exit activation handling for level completion
 * - Conditional processing based on game state flags
 * - Debug information output for development assistance
 * 
 * Provides the core update mechanism that drives the game's visual
 * and logical state forward each frame. This system coordinates
 * all animation subsystems, ensures proper collision detection,
 * and manages player movement processing, while respecting game
 * state conditions like game over or transition states that should
 * modify or pause certain update behaviors.
 */

void	update_animations(t_game *game)
{
	if (!game || !game->game_started)
		return ;
	update_player_animation(game);
	update_coin_animation(game);
	update_trap_animation(game);
	update_fire_animation(game);
	update_fireball_animation(game);
	update_exit_animation(game);
}

static void	check_collisions(t_game *game)
{
	if (!game || game->game_over)
		return ;
	check_all_collisions(game);
}

void	update_game(void *param)
{
	t_game	*game;

	game = param;
	if (!game)
		return ;
	handle_exit_activation(game);
	update_animations(game);
	if (!game->game_over && !game->transition_active)
	{
		check_collisions(game);
		handle_movement(game);
	}
}
