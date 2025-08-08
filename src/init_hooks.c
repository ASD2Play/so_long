/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_hooks.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 15:19:11 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:34:26 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Input and window event handling system.
 * Manages user interaction and window state changes.
 * Implements keyboard input processing with context-aware response,
 * window resize event handling for responsive display,
 * close request management for graceful application termination,
 * and proper hook registration with the MLX graphics library.
 * Includes safety checks to prevent input processing during
 * special game states (game over, transitions).
 */

static void	key_hook(mlx_key_data_t keydata, void *param)
{
	t_game	*game;

	game = param;
	if (!game)
		return ;
	if (keydata.key == MLX_KEY_ESCAPE && keydata.action == MLX_PRESS)
		game->exit_requested = true;
	if (game->game_over || game->transition_active)
		return ;
	handle_player_movement(game, keydata);
}

static void	resize_hook(int32_t width, int32_t height, void *param)
{
	t_game	*game;

	game = param;
	if (!game)
		return ;
	game->window_width = width;
	game->window_height = height;
}

static void	close_hook(void *param)
{
	t_game	*game;

	game = param;
	if (!game)
		return ;
	game->exit_requested = true;
}

int	init_game_hooks(t_game *game)
{
	if (!game || !game->mlx)
		return (0);
	mlx_key_hook(game->mlx, &key_hook, game);
	mlx_resize_hook(game->mlx, &resize_hook, game);
	mlx_close_hook(game->mlx, &close_hook, game);
	return (1);
}
