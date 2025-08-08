/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_game_hooks.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 13:51:00 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 14:26:01 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/**
 * Core game initialization system.
 * Establishes the foundation for the game's execution environment.
 * Sets up essential event hooks for game state management, player movement,
 * and keyboard input handling, initializes the game state with map data,
 * loads background and game components in proper sequence,
 * and prepares the start screen for initial player interaction.
 * Includes validation checks and cleanup mechanisms for initialization failures.
 */
int	init_game_hooks(t_game *game)
{
	printf("Setting up game hooks...\n");
	mlx_loop_hook(game->mlx, &ft_game_state_hook, game);
	mlx_loop_hook(game->mlx, &handle_movement, game);
	mlx_key_hook(game->mlx, &my_keyhook, game);
	printf("Loading start screen...\n");
	game->game_started = false;
	load_start_screen(game);
	return (1);
}

int	init_game(t_game *game, char *map_file)
{
	if (!game || !game->mlx || !map_file || !game->map.grid)
		return (0);
	cleanup_previous_state(game);
	init_game_states(game, map_file);
	update_hud(game);
	printf("Starting background...\n");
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
