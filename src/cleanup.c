/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/30 12:33:46 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:03:07 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Level transition cleanup functions.
 * Manages resource deallocation between game levels.
 * Handles the cleanup of background, player animations (idle and run frames),
 * game elements (coins, fire, traps, exit, fireballs),
 * and level structure (walls, map).
 * Resets game state variables to prepare for the next level initialization.
 */

void	free_walls(t_game *game);
void	free_player_sprites(t_game *game);
void	free_map(t_game *game);
void	cleanup_coins(t_game *game);
void	cleanup_fire(t_game *game);
void	cleanup_traps(t_game *game);
void	cleanup_exit(t_game *game);
void	cleanup_fireball(t_game *game);

static void	cleanup_background(t_game *game)
{
	if (game->background.image)
	{
		game->background.image->enabled = false;
		mlx_delete_image(game->mlx, game->background.image);
		game->background.image = NULL;
	}
}

static void	cleanup_player_idle_frames(t_game *game)
{
	int	i;

	i = 0;
	while (i < IDLE_FRAMES)
	{
		if (game->player.idle[i])
		{
			game->player.idle[i]->enabled = false;
			mlx_delete_image(game->mlx, game->player.idle[i]);
			game->player.idle[i] = NULL;
		}
		i++;
	}
}

static void	cleanup_player_run_frames(t_game *game)
{
	int	i;

	i = 0;
	while (i < RUN_FRAMES)
	{
		if (game->player.run_right[i])
		{
			game->player.run_right[i]->enabled = false;
			mlx_delete_image(game->mlx, game->player.run_right[i]);
			game->player.run_right[i] = NULL;
		}
		if (game->player.run_left[i])
		{
			game->player.run_left[i]->enabled = false;
			mlx_delete_image(game->mlx, game->player.run_left[i]);
			game->player.run_left[i] = NULL;
		}
		i++;
	}
}

static void	reset_game_states(t_game *game)
{
	game->coins_collected = 0;
	game->exit.is_active = false;
	game->changing_level = false;
	game->player.x = 0;
	game->player.y = 0;
	game->player.state = STATE_IDLE;
	game->player.is_moving = false;
	game->fireball.fireball_count = 0;
}

void	cleanup_before_next_level(t_game *game)
{
	if (!game)
		return ;
	cleanup_background(game);
	cleanup_player_idle_frames(game);
	cleanup_player_run_frames(game);
	cleanup_coins(game);
	cleanup_fire(game);
	cleanup_traps(game);
	cleanup_exit(game);
	cleanup_fireball(game);
	free_walls(game);
	free_map(game);
	reset_game_states(game);
}
