/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fire_update.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 16:08:48 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:23:06 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Fire animation control system.
 * Manages the visual behavior and animation cycle of fire hazards.
 * Implements periodic visibility toggling for intermittent fire effect,
 * handles frame advancement with proper timing for fluid animation,
 * updates fire sprite appearance based on current animation state,
 * and includes safety checks to prevent animation during game state transitions.
 */

static void	toggle_fire_visibility(t_game *game)
{
	int	i;

	game->fire.is_visible = !game->fire.is_visible;
	game->fire.visibility_timer = mlx_get_time();
	i = 0;
	while (i < game->fire.fire_count)
	{
		if (game->fire.images[i])
		{
			game->fire.images[i]->enabled = game->fire.is_visible;
			game->fire.images[i]->instances[0].z = FIRE_Z;
		}
		i++;
	}
}

static void	advance_fire_frame(t_game *game)
{
	game->fire.frame_current = (game->fire.frame_current + 1) % FIRE_FRAMES;
	update_fire(&game->fire);
	game->fire.last_update = mlx_get_time();
}

void	update_fire_animation(void *param)
{
	t_game	*game;
	double	current_time;

	game = (t_game *)param;
	current_time = mlx_get_time();
	if (!game || game->fire.fire_count == 0
		|| game->game_over || game->changing_level)
		return ;
	if (current_time - game->fire.visibility_timer >= FIRE_CYCLE_DURATION)
		toggle_fire_visibility(game);
	if (game->fire.is_visible
		&& current_time - game->fire.last_update >= FIRE_ANIM_SPEED)
		advance_fire_frame(game);
}
