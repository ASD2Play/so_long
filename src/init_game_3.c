/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_game_3.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 14:36:56 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:31:24 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Game initialization system.
 * Orchestrates the complete setup process for the game environment.
 * Implements a structured approach to component initialization with
 * separate phases for better error handling and resource management.
 * Sets up essential game hooks for state management, input handling,
 * and movement processing, initializes visual 
 * components (background, player, UI),
 * and prepares the start screen for initial game presentation.
 * Includes comprehensive error reporting and cleanup mechanisms.
 */

static int	init_game_components_part3(t_game *game)
{
	if (!player_init_wrapper(game, game->current_level))
	{
		ft_printf("Fatal error initializing: player\n");
		return (0);
	}
	if (!text_init_wrapper(game, game->current_level))
		ft_printf("Warning: Non-critical component failed: text\n");
	return (1);
}

static int	init_game_components(t_game *game)
{
	ft_printf("Starting game components...\n");
	if (!init_game_components_part1(game))
		return (0);
	if (!init_game_components_part2(game))
		return (0);
	if (!init_game_components_part3(game))
		return (0);
	return (1);
}

static int	init_game_hooks(t_game *game)
{
	ft_printf("Setting up game hooks...\n");
	mlx_loop_hook(game->mlx, &ft_game_state_hook, game);
	mlx_loop_hook(game->mlx, &handle_movement, game);
	mlx_key_hook(game->mlx, &my_keyhook, game);
	ft_printf("Loading start screen...\n");
	game->game_started = false;
	load_start_screen_simple(game);
	return (1);
}

int	init_game(t_game *game, char *map_file)
{
	if (!game || !game->mlx || !map_file || !game->map.grid)
		return (0);
	cleanup_previous_state(game);
	init_game_states(game, map_file);
	update_hud(game);
	ft_printf("Starting background...\n");
	if (!init_background(game, game->current_level))
		return (0);
	if (!init_game_components(game))
	{
		cleanup_previous_state(game);
		return (0);
	}
	if (!init_game_hooks(game))
	{
		cleanup_previous_state(game);
		return (0);
	}
	return (1);
}
