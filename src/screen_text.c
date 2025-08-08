/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   screen_text.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 14:24:04 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:55:07 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Score confirmation notification system.
 * Provides visual feedback for successful score recording.
 * Implements:
 * - Dynamic text generation for score confirmation messages
 * - Centered text positioning for optimal visibility
 * - Proper resource management with previous message cleanup
 * - Z-index prioritization to ensure visibility above other elements
 * - String formatting with buffer size safety
 * 
 * Creates a user feedback mechanism that confirms when player scores
 * have been successfully recorded to persistent storage, enhancing
 * the user experience by providing clear confirmation of data persistence.
 * The system ensures proper cleanup of previous messages to prevent
 * resource leaks and visual artifacts.
 */

void	create_confirmation_text(t_game *game)
{
	char	confirmation_text[60];

	snprintf(confirmation_text, sizeof(confirmation_text),
		"Your score has been successfully recorded!");
	if (game->text.score_confirmation)
	{
		mlx_delete_image(game->mlx, game->text.score_confirmation);
		game->text.score_confirmation = NULL;
	}
	game->text.score_confirmation = mlx_put_string(game->mlx, confirmation_text,
			(WINDOW_WIDTH - strlen(confirmation_text) * 10) / 2,
			WINDOW_HEIGHT / 2 - 20);
	if (game->text.score_confirmation)
	{
		game->text.score_confirmation->instances[0].z = SCREEN_Z + 15;
		game->text.score_confirmation->enabled = true;
	}
}
