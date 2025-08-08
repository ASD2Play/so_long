/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_game.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/21 10:04:15 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:33:45 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Game state initialization and cleanup system.
 * Manages the complete lifecycle of game state variables and resources.
 * Implements comprehensive game state initialization with level detection,
 * resets all gameplay counters and flags to default values,
 * provides systematic cleanup of previous game elements to prevent memory leaks,
 * and includes component initialization wrappers for 
 * standardized resource setup.
 * Ensures proper game state for both new games and level transitions.
 */

void	init_game_states(t_game *game, char *map_file)
{
	game->moves_count = 0;
	game->game_over = false;
	game->changing_level = false;
	game->current_level = 1;
	if (strstr(map_file, "map2.ber"))
		game->current_level = 2;
	game->needs_next_map = false;
	game->exit.is_active = false;
	game->exit.frame_current = 0;
	game->exit.last_time = 0;
	game->exit.images[0] = NULL;
	game->coins_collected = 0;
	game->score = 0;
	game->lives = INITIAL_LIVES;
	game->high_score = 0;
	game->score_display = NULL;
	game->lives_display = NULL;
	game->text.hud_enabled = true;
	game->text.counter_str[0] = '\0';
	game->transition_active = false;
	game->game_started = false;
	game->exit_requested = false;
	update_hud(game);
}

void	cleanup_previous_state(t_game *game)
{
	free_player_sprites(game);
	cleanup_coins(game);
	cleanup_fire(game);
	cleanup_traps(game);
	cleanup_exit(game);
	cleanup_fireball(game);
	cleanup_text(game);
}

int	walls_init_wrapper(t_game *game, int level)
{
	(void)level;
	return (init_walls(game));
}

int	trap_init_wrapper(t_game *game, int level)
{
	(void)level;
	return (init_trap(game));
}

int	fire_init_wrapper(t_game *game, int level)
{
	(void)level;
	return (init_fire(game));
}
