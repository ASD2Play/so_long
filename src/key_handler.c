/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_handler.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/21 10:08:16 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:35:16 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Game input and startup control system.
 * Manages keyboard input processing and game initialization sequence.
 * Handles critical keyboard events (escape for exit, enter for game start),
 * implements clean transition from start screen to active gameplay,
 * manages resource cleanup during state transitions,
 * and ensures proper visibility of player and hazard elements
 * when transitioning to active gameplay state.
 * Provides graceful application termination with resource cleanup.
 */

static void	enable_player_idle(t_game *game);
static void	enable_player_and_traps(t_game *game);
static void	handle_start_game(t_game *game);

void	my_keyhook(mlx_key_data_t keydata, void *param)
{
	t_game	*game;

	game = param;
	if (keydata.action == MLX_PRESS || keydata.action == MLX_REPEAT)
	{
		if (keydata.key == MLX_KEY_ESCAPE)
		{
			mlx_close_window(game->mlx);
			return ;
		}
		if (!game->game_started && keydata.key == MLX_KEY_ENTER)
			handle_start_game(game);
	}
}

void	close_game(void *param)
{
	t_game	*game;

	game = param;
	if (!game)
		return ;
	mlx_terminate(game->mlx);
	game->mlx = NULL;
	exit(EXIT_SUCCESS);
}

static void	handle_start_game(t_game *game)
{
	if (game->screens.start_screen)
	{
		game->screens.start_screen->enabled = false;
		mlx_delete_image(game->mlx, game->screens.start_screen);
		game->screens.start_screen = NULL;
	}
	if (game->text.start_instruction)
	{
		game->text.start_instruction->enabled = false;
		mlx_delete_image(game->mlx, game->text.start_instruction);
		game->text.start_instruction = NULL;
	}
	game->game_started = true;
	game->player.state = STATE_IDLE;
	game->player.is_moving = false;
	game->player.frame = 0;
	game->player.last_update = mlx_get_time();
	enable_player_and_traps(game);
}

static void	enable_player_idle(t_game *game)
{
	uint32_t	j;

	if (game->player.idle[0])
	{
		game->player.idle[0]->enabled = true;
		j = 0;
		while (j < game->player.idle[0]->count)
		{
			game->player.idle[0]->instances[j].enabled = true;
			j++;
		}
	}
}

static void	enable_player_and_traps(t_game *game)
{
	int			f;
	uint32_t	j;

	enable_player_idle(game);
	f = 0;
	while (f < TRAP_FRAMES)
	{
		if (game->trap.frames[f])
		{
			game->trap.frames[f]->enabled = true;
			j = 0;
			while (j < game->trap.frames[f]->count)
			{
				game->trap.frames[f]->instances[j].enabled = true;
				j++;
			}
		}
		f++;
	}
}
