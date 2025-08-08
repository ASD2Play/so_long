/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_animation.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 13:01:06 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:15:59 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Exit portal animation system.
 * Manages the frame-by-frame animation of the level exit portal.
 * Implements time-based animation transitions between portal frames,
 * handles proper enabling/disabling of animation frames,
 * and controls z-index for correct rendering order.
 * Provides complete animation cycle management with frame cycling
 * and visibility control based on portal activation state.
 */

static void	disable_current_frame(t_game *game)
{
	mlx_instance_t	*instance;

	if (game->exit.images[game->exit.frame_current])
	{
		instance = &game->exit.images[game->exit.frame_current]->instances[0];
		instance->enabled = false;
	}
}

static void	enable_next_frame(t_game *game)
{
	mlx_instance_t	*instance;

	game->exit.frame_current = (game->exit.frame_current + 1) % EXIT_FRAMES;
	if (game->exit.images[game->exit.frame_current])
	{
		instance = &game->exit.images[game->exit.frame_current]->instances[0];
		instance->enabled = true;
		instance->z = EXIT_Z;
	}
}

static void	disable_all_frames(t_game *game)
{
	int	i;

	i = 0;
	while (i < EXIT_FRAMES)
	{
		if (game->exit.images[i])
			game->exit.images[i]->instances[0].enabled = false;
		i++;
	}
}

static void	update_exit_frames(t_game *game)
{
	double	current_time;

	if (!game->exit.is_active)
	{
		disable_all_frames(game);
		return ;
	}
	current_time = mlx_get_time();
	if (current_time - game->exit.last_time >= 0.2)
	{
		disable_current_frame(game);
		enable_next_frame(game);
		game->exit.last_time = current_time;
	}
}

void	update_exit_animation(void *param)
{
	t_game	*game;

	game = (t_game *)param;
	if (!game || !game->mlx)
		return ;
	update_exit_frames(game);
}
