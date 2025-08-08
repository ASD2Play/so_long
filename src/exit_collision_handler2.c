/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_collision_handler2.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 13:15:05 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:17:17 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Exit portal collision and level progression handler.
 * Manages player interaction with the exit portal and level transitions.
 * Detects when player reaches the active exit portal, handles level completion,
 * orchestrates the cleanup and initialization process between levels,
 * and manages special case handling for final level completion.
 * Implements the core level progression mechanic of the game.
 */

void	handle_exit_collision(t_game *game)
{
	if (!game || !game->mlx || !game->exit.is_active)
		return ;
	if (!is_player_at_exit(game))
		return ;
	if (game->current_level == 2)
	{
		handle_map2_completion(game);
		return ;
	}
	game->changing_level = true;
	cleanup_before_next_level(game);
	clean_fireballs_for_transition(game);
	reset_game_state_for_next_level(game);
	if (!load_and_init_map2(game))
		return ;
	if (!init_map2_components(game))
		return ;
	update_hud(game);
	update_animations_for_map2(game);
}
