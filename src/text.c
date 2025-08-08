/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   text.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/27 18:01:37 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:57:22 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Heads-Up Display (HUD) management system.
 * Provides real-time game information to the player.
 * Implements:
 * - Game title display with centered positioning
 * - Score tracking with dynamic value updating and decorative formatting
 * - Lives counter with visual heart symbols
 * - Proper resource management with previous element cleanup
 * - Z-index prioritization for consistent visibility
 * 
 * Creates a comprehensive information display system that keeps
 * the player informed of critical game statistics (score, lives)
 * while maintaining visual consistency through proper positioning
 * and formatting. The system handles proper cleanup of previous
 * display elements to prevent resource leaks and ensures all
 * text elements are properly layered with appropriate z-index values.
 */

int	init_text(t_game *game)
{
	if (!game || !game->mlx)
		return (0);
	game->text.hud_enabled = true;
	return (1);
}

static void	delete_old_hud(t_game *game)
{
	if (game->score_display)
	{
		mlx_delete_image(game->mlx, game->score_display);
		game->score_display = NULL;
	}
	if (game->lives_display)
	{
		mlx_delete_image(game->mlx, game->lives_display);
		game->lives_display = NULL;
	}
	if (game->text.title_display)
	{
		mlx_delete_image(game->mlx, game->text.title_display);
		game->text.title_display = NULL;
	}
}

static void	create_title_text(t_game *game, int title_x, int title_y)
{
	char	title_text[100];

	snprintf(title_text, 100, "S O L O N G 4 2");
	game->text.title_display = mlx_put_string(game->mlx, title_text,
			title_x, title_y);
	if (game->text.title_display)
	{
		game->text.title_display->instances[0].z = HUD_Z;
		game->text.title_display->enabled = true;
	}
}

static void	create_score_text(t_game *game, int score_x, int score_y)
{
	char	score_text[100];

	if (game->score > 0)
		snprintf(score_text, 100, "★ S C O R E : %d ★", game->score);
	else
		snprintf(score_text, 100, "★ S C O R E : 0 ★");
	game->score_display = mlx_put_string(game->mlx, score_text,
			score_x, score_y);
	if (game->score_display)
	{
		game->score_display->instances[0].z = HUD_Z;
		game->score_display->enabled = true;
	}
}

void	update_hud(t_game *game)
{
	char	lives_text[100];
	int		title_x;
	int		title_y;
	int		score_x;

	if (!game || !game->mlx)
		return ;
	delete_old_hud(game);
	title_x = (WINDOW_WIDTH / 2) - 110;
	title_y = (WINDOW_HEIGHT / 2) - 50;
	score_x = (WINDOW_WIDTH / 2) - 150;
	create_title_text(game, title_x, title_y);
	create_score_text(game, score_x, title_y + 40);
	snprintf(lives_text, 100, "♥ L I V E S : %d ♥", game->lives);
	game->lives_display = mlx_put_string(game->mlx, lives_text,
			score_x, title_y + 80);
	if (game->lives_display)
	{
		game->lives_display->instances[0].z = HUD_Z;
		game->lives_display->enabled = true;
	}
}
