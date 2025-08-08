/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   start_screen.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 14:27:28 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:56:37 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Game start screen management system.
 * Handles the initial game presentation and start prompt.
 * Implements:
 * - Start screen background image loading and positioning
 * - Instruction text creation with proper centering
 * - Z-index management for correct visual layering
 * - Resource cleanup for previous instances
 * - Game state initialization for pre-gameplay state
 * 
 * Provides both simple and enhanced start screen options:
 * 1. Simple version with just the background image
 * 2. Complete version with instructional text prompting user action
 * 
 * The system ensures proper visual presentation before gameplay begins,
 * with clear instructions for the player on how to start the game,
 * while maintaining appropriate game state flags to prevent
 * premature gameplay activation.
 */

void	*create_start_screen_image(t_game *game)
{
	mlx_texture_t	*texture;
	const char		*image_path;

	image_path = "assets/images/game_start.png";
	texture = mlx_load_png(image_path);
	if (!texture)
		return (NULL);
	game->screens.start_screen = mlx_texture_to_image(game->mlx, texture);
	mlx_delete_texture(texture);
	if (!game->screens.start_screen)
		return (NULL);
	if (mlx_image_to_window(game->mlx, game->screens.start_screen, 0, 0) < 0)
		return (NULL);
	return (game->screens.start_screen);
}

void	load_start_screen_simple(t_game *game)
{
	if (!game)
		return ;
	game->game_started = false;
	game->screens.start_screen = create_start_screen_image(game);
	if (!game->screens.start_screen)
		return ;
	game->screens.start_screen->instances[0].z = SCREEN_Z + 10;
	game->screens.start_screen->enabled = true;
}

void	load_start_screen(t_game *game)
{
	char	*instruction_text;

	if (!game)
		return ;
	game->game_started = false;
	game->screens.start_screen = create_start_screen_image(game);
	if (!game->screens.start_screen)
		return ;
	game->screens.start_screen->instances[0].z = SCREEN_Z + 10;
	game->screens.start_screen->enabled = true;
	instruction_text = "Press SPACE to start the game";
	if (game->text.start_instruction)
	{
		mlx_delete_image(game->mlx, game->text.start_instruction);
		game->text.start_instruction = NULL;
	}
	game->text.start_instruction = mlx_put_string(game->mlx, instruction_text,
			(WINDOW_WIDTH - strlen(instruction_text) * 10) / 2,
			WINDOW_HEIGHT / 2 + 100);
	if (game->text.start_instruction)
	{
		game->text.start_instruction->instances[0].z = SCREEN_Z + 11;
		game->text.start_instruction->enabled = true;
	}
}
