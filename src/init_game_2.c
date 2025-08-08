/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_game_2.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/21 10:04:15 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:30:48 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Game state management hook.
 * Serves as the central controller for game state transitions and UI updates.
 * Handles different game states including title screen, active gameplay,
 * game over sequence, and exit request processing.
 * Manages timed auto-exit after game completion, proper UI visibility
 * during game over state, and ensures appropriate visual elements
 * are displayed based on current game state.
 * Acts as the main state machine for the game's execution flow.
 */

static void	show_game_over_ui(t_game *game)
{
	if (game->text.title_display)
		game->text.title_display->enabled = true;
	if (game->text.score_confirmation)
		game->text.score_confirmation->enabled = true;
}

static void	handle_game_over_state(t_game *game)
{
	double	current_time;
	double	elapsed;

	current_time = mlx_get_time();
	elapsed = current_time - game->game_end_time;
	disable_player_sprites_simple(game);
	show_game_over_ui(game);
	if (elapsed >= 60.0)
		mlx_close_window(game->mlx);
}

void	ft_game_state_hook(void *param)
{
	t_game	*game;

	game = param;
	if (!game)
		return ;
	if (game->exit_requested)
	{
		mlx_close_window(game->mlx);
		return ;
	}
	if (game->game_over)
	{
		handle_game_over_state(game);
		return ;
	}
	if (!game->game_started)
	{
		update_title_screen(game);
		return ;
	}
	handle_gameplay(game);
}
