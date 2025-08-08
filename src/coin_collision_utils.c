/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coin_collision_utils.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/03 02:23:54 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:05:06 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Coin collision detection system.
 * Implements bounding box collision detection between player and coins.
 * Calculates player and coin boundaries, checks for intersections,
 * and processes coin collection events when collisions are detected.
 * Tracks collected coins and updates game state accordingly.
 */

static int	get_player_bounds(t_game *game, int bounds[4])
{
	bounds[0] = game->player.x;
	bounds[1] = game->player.x + PLAYER_WIDTH;
	bounds[2] = game->player.y;
	bounds[3] = game->player.y + PLAYER_HEIGHT;
	return (1);
}

static int	get_coin_bounds(t_game *game, int i, int bounds[4])
{
	bounds[0] = game->coin.positions_x[i];
	bounds[1] = game->coin.positions_x[i] + COIN_SIZE;
	bounds[2] = game->coin.positions_y[i];
	bounds[3] = game->coin.positions_y[i] + COIN_SIZE;
	return (1);
}

static int	check_coin_collision(t_game *game, int i)
{
	int	p_bounds[4];
	int	c_bounds[4];

	get_player_bounds(game, p_bounds);
	get_coin_bounds(game, i, c_bounds);
	if (p_bounds[1] > c_bounds[0] && p_bounds[0] < c_bounds[1]
		&& p_bounds[3] > c_bounds[2] && p_bounds[2] < c_bounds[3])
		return (1);
	return (0);
}

void	check_coin_collection(t_game *game)
{
	int	i;

	if (!game)
		return ;
	i = 0;
	while (i < game->coin.coin_count)
	{
		if (!game->coin.collected[i] && check_coin_collision(game, i))
		{
			game->coin.collected[i] = true;
			disable_collected_coin(game, i);
			update_score_and_hud(game, i);
			game->coins_collected++;
		}
		i++;
	}
}
