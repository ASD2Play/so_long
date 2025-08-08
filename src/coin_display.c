/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coin_display.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 03:42:20 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:05:56 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * HUD (Heads-Up Display) text management.
 * Handles the creation and positioning of game information text elements.
 * Manages the display of game title, player score, and remaining lives.
 * Implements proper cleanup of previous text displays before creating new ones
 * to prevent memory leaks during updates.
 */

static void	clean_old_displays(t_game *game)
{
	if (game->score_display)
	{
		mlx_delete_image(game->mlx, game->score_display);
		game->score_display = NULL;
	}
	if (game->text.title_display)
	{
		mlx_delete_image(game->mlx, game->text.title_display);
		game->text.title_display = NULL;
	}
	if (game->lives_display)
	{
		mlx_delete_image(game->mlx, game->lives_display);
		game->lives_display = NULL;
	}
}

static void	prepare_hud_text(t_game *game, char *score_text, char *lives_text)
{
	if (game->score > 0)
		snprintf(score_text, 50, "★ S C O R E: %d ★", game->score);
	else
		snprintf(score_text, 50, "★ S C O R E: 0 ★");
	snprintf(lives_text, 50, "♥ L I V E S: %d ♥", game->lives);
}

void	create_hud_text_displays(t_game *game)
{
	char	score_text[50];
	char	lives_text[50];
	char	*title_text;
	int		tx;
	int		ty;

	title_text = "S O L O N G 4 2";
	prepare_hud_text(game, score_text, lives_text);
	clean_old_displays(game);
	tx = (WINDOW_WIDTH / 2) - 20;
	ty = (WINDOW_HEIGHT / 2) - 20;
	game->text.title_display = mlx_put_string(game->mlx,
			title_text, tx, ty);
	game->score_display = mlx_put_string(game->mlx,
			score_text, tx, ty + 40);
	game->lives_display = mlx_put_string(game->mlx,
			lives_text, tx, ty + 80);
}
