/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   disable_sprites_3.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 14:26:44 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:14:41 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Game element disabling system.
 * Provides comprehensive functions for hiding all game visual elements.
 * Manages the disabling of hazards (fire, fireballs), 
 * level features (exit portal),
 * UI elements (score, lives, title), and player 
 * states (idle, run, die animations).
 * Implements a structured approach to element 
 * disabling for game state transitions,
 * screen changes, and level resets.
 */

void	disable_fire_and_exit(t_game *game)
{
	int	i;

	if (game->fire.fire_count > 0)
	{
		i = 0;
		while (i < game->fire.fire_count)
		{
			if (game->fire.images[i])
				game->fire.images[i]->enabled = false;
			i++;
		}
	}
	i = 0;
	while (i < EXIT_FRAMES)
	{
		if (game->exit.images[i] && game->exit.images[i]->instances)
			game->exit.images[i]->instances[0].enabled = false;
		i++;
	}
}

void	disable_fireball_and_hud(t_game *game)
{
	int	i;

	if (game->fireball.fireball_count > 0)
	{
		i = 0;
		while (i < game->fireball.fireball_count)
		{
			if (game->fireball.images[i])
				game->fireball.images[i]->enabled = false;
			i++;
		}
	}
	if (game->score_display)
		game->score_display->enabled = false;
	if (game->lives_display)
		game->lives_display->enabled = false;
	if (game->text.title_display)
		game->text.title_display->enabled = false;
}

void	disable_other_elements(t_game *game)
{
	disable_fire_and_exit(game);
	disable_fireball_and_hud(game);
}

void	disable_game_elements(t_game *game)
{
	if (!game)
		return ;
	disable_player_sprites_simple(game);
	disable_player_run_sprites(game);
	disable_player_die_sprites(game);
	disable_coin_sprites(game);
	disable_trap_sprites(game);
	disable_other_elements(game);
}
