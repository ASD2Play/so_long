/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game_state.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 14:37:56 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:28:09 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Game state management system.
 * Handles critical game progression and completion states.
 * Manages exit portal activation when all collectibles are gathered,
 * controls visibility of UI elements during game over sequence,
 * implements timed auto-exit functionality after game completion,
 * and ensures proper state transitions between gameplay phases.
 * Provides central coordination for game progression logic.
 */

static void	activate_exit(t_game *game)
{
	int	i;

	game->exit.is_active = true;
	game->exit.frame_current = 0;
	game->exit.last_time = mlx_get_time();
	i = 0;
	while (i < EXIT_FRAMES)
	{
		if (game->exit.images[i])
			game->exit.images[i]->instances[0].enabled = false;
		i++;
	}
	if (game->exit.images[0])
		game->exit.images[0]->instances[0].enabled = true;
}

void	check_game_state(t_game *game)
{
	int	all_coins;
	int	exit_inactive;

	if (!game)
		return ;
	all_coins = (game->coins_collected >= game->map.collectibles);
	exit_inactive = !game->exit.is_active;
	if (all_coins && exit_inactive)
		activate_exit(game);
}

void	update_game_over_state(void *param)
{
	t_game	*game;
	double	current_time;
	double	elapsed;
	int		seconds_remaining;

	game = param;
	if (!game || !game->game_over)
		return ;
	if (game->score_display && game->score_display != game->text.title_display)
		game->score_display->enabled = false;
	if (game->lives_display)
		game->lives_display->enabled = false;
	if (game->text.title_display)
		game->text.title_display->enabled = true;
	if (game->text.score_confirmation)
		game->text.score_confirmation->enabled = true;
	current_time = mlx_get_time();
	elapsed = current_time - game->game_end_time;
	seconds_remaining = 60 - (int)elapsed;
	if (seconds_remaining <= 0)
	{
		game->exit_requested = true;
		return ;
	}
}
