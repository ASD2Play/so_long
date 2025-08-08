/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fire_collision.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 00:40:02 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:19:32 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Fire collision response system.
 * Handles player interaction with fire hazards and manages death sequence.
 * Implements detailed collision detection between player and fire elements,
 * processes player state changes upon fire contact (transition to death state),
 * decrements player lives, updates HUD display, and disables normal animation
 * sprites to prepare for death animation sequence.
 */

int	check_fire_player_collision(t_game *game, int i, int *player_coords)
{
	int	fire_coords[4];
	int	collision;

	fire_coords[0] = game->fire.positions_x[i];
	fire_coords[1] = game->fire.positions_x[i] + FIRE_SIZE;
	fire_coords[2] = game->fire.positions_y[i];
	fire_coords[3] = game->fire.positions_y[i] + FIRE_SIZE;
	collision = 0;
	if (player_coords[1] > fire_coords[0])
		if (player_coords[0] < fire_coords[1])
			if (player_coords[3] > fire_coords[2])
				if (player_coords[2] < fire_coords[3])
					collision = 1;
	if (collision)
	{
		printf("\n=== COLLISION WITH FIRE ===\n");
		handle_fire_collision(game);
		return (1);
	}
	return (0);
}

void	handle_fire_collision(t_game *game)
{
	int	j;

	game->player.state = STATE_DIE;
	game->lives--;
	update_hud(game);
	game->player.death_timer = mlx_get_time();
	j = 0;
	while (j < IDLE_FRAMES)
	{
		if (game->player.idle[j])
			game->player.idle[j]->instances[0].enabled = false;
		j++;
	}
	j = 0;
	while (j < RUN_FRAMES)
	{
		if (game->player.run_right[j])
			game->player.run_right[j]->instances[0].enabled = false;
		if (game->player.run_left[j])
			game->player.run_left[j]->instances[0].enabled = false;
		j++;
	}
}
