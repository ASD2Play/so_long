/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   screen.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/06 20:53:11 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:55:51 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Game over screen management system.
 * Handles the transition to and display of the game over state.
 * Implements:
 * - Comprehensive cleanup of HUD and gameplay elements
 * - Game over screen image loading with proper z-index prioritization
 * - Final score display with decorative formatting
 * - Score persistence confirmation messaging
 * - Complete player sprite disabling for clean visual state
 * 
 * Provides a complete end-game experience by transitioning from
 * active gameplay to a final score display with appropriate visual
 * feedback. The system ensures all gameplay elements are properly
 * disabled and cleaned up, while new end-game specific elements
 * are loaded and displayed with correct layering and positioning.
 * Includes timestamp recording of game end for potential time-based
 * effects or statistics.
 */

void	game_state_hook(void *param);

static void	clean_hud_elements(t_game *game)
{
	if (game->text.title_display)
	{
		game->text.title_display->enabled = false;
		mlx_delete_image(game->mlx, game->text.title_display);
		game->text.title_display = NULL;
	}
	if (game->score_display)
	{
		game->score_display->enabled = false;
		mlx_delete_image(game->mlx, game->score_display);
		game->score_display = NULL;
	}
	if (game->lives_display)
	{
		game->lives_display->enabled = false;
		mlx_delete_image(game->mlx, game->lives_display);
		game->lives_display = NULL;
	}
}

static void	load_game_over_image(t_game *game)
{
	mlx_texture_t	*texture;
	const char		*image_path;

	image_path = "assets/images/game_over.png";
	texture = mlx_load_png(image_path);
	if (!texture)
		return ;
	if (game->screens.game_over)
	{
		mlx_delete_image(game->mlx, game->screens.game_over);
		game->screens.game_over = NULL;
	}
	game->screens.game_over = mlx_texture_to_image(game->mlx, texture);
	mlx_delete_texture(texture);
	if (!game->screens.game_over)
		return ;
	if (mlx_image_to_window(game->mlx, game->screens.game_over, 0, 0) < 0)
		return ;
	game->screens.game_over->instances[0].z = SCREEN_Z + 10;
	game->screens.game_over->enabled = true;
}

static void	create_score_text(t_game *game)
{
	char	score_text[100];

	snprintf(score_text, sizeof(score_text), "★★★ FINAL SCORE: %d ★★★",
		game->score);
	if (game->text.title_display)
	{
		mlx_delete_image(game->mlx, game->text.title_display);
		game->text.title_display = NULL;
	}
	game->text.title_display = mlx_put_string(game->mlx, score_text,
			(WINDOW_WIDTH - strlen(score_text) * 10) / 2,
			WINDOW_HEIGHT / 2 - 80);
	if (game->text.title_display)
	{
		game->text.title_display->instances[0].z = SCREEN_Z + 20;
		game->text.title_display->enabled = true;
	}
}

void	load_game_over_screen(t_game *game)
{
	int	i;

	if (!game)
		return ;
	game->game_over = true;
	game->game_end_time = mlx_get_time();
	disable_game_elements(game);
	clean_hud_elements(game);
	load_game_over_image(game);
	i = 0;
	while (i < IDLE_FRAMES)
	{
		if (game->player.idle[i])
			game->player.idle[i]->enabled = false;
		i++;
	}
	create_score_text(game);
	create_confirmation_text(game);
}
