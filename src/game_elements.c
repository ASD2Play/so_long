/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game_elements.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 11:40:00 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:27:32 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Game element visibility restoration system.
 * Manages the re-enabling of visual elements after state transitions.
 * Implements systematic restoration of HUD components (score, lives, title),
 * player animation sprites, hazard elements (fireballs, fire traps),
 * and ensures proper visibility state based on current game conditions.
 * Provides structured approach to maintaining visual consistency
 * after screen changes or game state modifications.
 */

static void	update_hud_elements(t_game *game)
{
	if (!game->game_over)
	{
		if (game->text.title_display)
			game->text.title_display->enabled = true;
		if (game->score_display)
			game->score_display->enabled = true;
		if (game->lives_display)
			game->lives_display->enabled = true;
	}
}

static void	update_player_elements(t_game *game)
{
	if (game->player.idle[0])
	{
		game->player.idle[0]->enabled = true;
		if (game->player.idle[0]->count > 0)
			game->player.idle[0]->instances[0].enabled = true;
	}
}

static void	update_fireball_elements(t_game *game)
{
	int	frame;
	int	i;
	int	is_current;

	if (game->fireball.fireball_count <= 0)
		return ;
	game->fireball.is_active = true;
	frame = -1;
	while (++frame < 9)
	{
		if (!game->fireball.images[frame])
			continue ;
		game->fireball.images[frame]->enabled = true;
		i = -1;
		while (++i < game->fireball.fireball_count)
		{
			if (game->fireball.images[frame]->instances)
			{
				is_current = (frame == game->fireball.frame_current);
				game->fireball.images[frame]->instances[i].enabled = is_current;
			}
		}
	}
}

void	update_fire_elements(t_game *game)
{
	int	i;
	int	is_visible;

	if (game->fire.fire_count <= 0)
		return ;
	game->fire.is_active = true;
	i = -1;
	while (++i < game->fire.fire_count)
	{
		if (game->fire.images[i])
		{
			game->fire.images[i]->enabled = game->fire.is_visible;
			if (game->fire.images[i]->instances)
			{
				is_visible = game->fire.is_visible;
				game->fire.images[i]->instances[0].enabled = is_visible;
			}
		}
	}
}

void	update_game_elements(t_game *game)
{
	update_hud_elements(game);
	update_player_elements(game);
	update_fireball_elements(game);
	update_fire_elements(game);
}
