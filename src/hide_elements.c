/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hide_elements.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 11:40:53 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:28:57 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Game element visibility control system.
 * Provides comprehensive functions for hiding game visual elements.
 * Implements systematic disabling of player animations (idle, run),
 * collectibles (regular and gold coins), hazards (traps, fireballs, fire),
 * and HUD components (score, lives) for screen transitions.
 * Ensures clean visual state for title screen display by hiding
 * gameplay elements while maintaining background visibility.
 */

void	hide_player_elements(t_game *game)
{
	int	i;

	i = -1;
	while (++i < IDLE_FRAMES)
		if (game->player.idle[i])
			game->player.idle[i]->enabled = false;
	i = -1;
	while (++i < RUN_FRAMES)
	{
		if (game->player.run_right[i])
			game->player.run_right[i]->enabled = false;
		if (game->player.run_left[i])
			game->player.run_left[i]->enabled = false;
	}
}

void	hide_collectibles(t_game *game)
{
	int	frame;

	frame = -1;
	while (++frame < COIN_FRAMES)
	{
		if (game->coin.images[frame])
			game->coin.images[frame]->enabled = false;
		if (game->coin.gold_images[frame])
			game->coin.gold_images[frame]->enabled = false;
	}
}

void	hide_hazards(t_game *game)
{
	int	i;

	i = -1;
	while (++i < TRAP_FRAMES)
		if (game->trap.frames[i])
			game->trap.frames[i]->enabled = false;
	i = -1;
	while (++i < 9)
		if (game->fireball.images[i])
			game->fireball.images[i]->enabled = false;
	i = -1;
	while (++i < game->fire.fire_count)
		if (game->fire.images[i])
			game->fire.images[i]->enabled = false;
}

void	hide_hud(t_game *game)
{
	if (game->score_display)
		game->score_display->enabled = false;
	if (game->lives_display)
		game->lives_display->enabled = false;
	update_hud(game);
}

void	update_title_screen(t_game *game)
{
	if (game->background.image)
		game->background.image->enabled = true;
	hide_player_elements(game);
	hide_collectibles(game);
	hide_hazards(game);
	hide_hud(game);
}
