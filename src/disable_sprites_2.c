/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   disable_sprites_2.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 14:26:11 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:11:45 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Game element visibility control functions.
 * Manages the disabling of collectible and hazard sprites.
 * Implements systematic disabling of coin
 *  animations (both regular and gold variants)
 * and trap animation sequences by turning off visibility for all instances.
 * Ensures proper cleanup of visual elements when changing game states
 * or transitioning between levels.
 */

void	disable_coin_sprites_1(t_game *game, int frame)
{
	size_t	i;

	if (game->coin.images[frame])
	{
		game->coin.images[frame]->enabled = false;
		i = 0;
		while (i < game->coin.images[frame]->count)
		{
			if (game->coin.images[frame]->instances)
				game->coin.images[frame]->instances[i].enabled = false;
			i++;
		}
	}
}

void	disable_coin_sprites_2(t_game *game, int frame)
{
	size_t	i;

	if (game->coin.gold_images[frame])
	{
		game->coin.gold_images[frame]->enabled = false;
		i = 0;
		while (i < game->coin.gold_images[frame]->count)
		{
			if (game->coin.gold_images[frame]->instances)
				game->coin.gold_images[frame]->instances[i].enabled = false;
			i++;
		}
	}
}

void	disable_coin_sprites(t_game *game)
{
	int	frame;

	if (game->coin.coin_count > 0)
	{
		frame = 0;
		while (frame < COIN_FRAMES)
		{
			disable_coin_sprites_1(game, frame);
			disable_coin_sprites_2(game, frame);
			frame++;
		}
	}
}

void	disable_trap_sprites(t_game *game)
{
	int		f;
	size_t	i;

	if (game->trap.trap_count > 0)
	{
		f = 0;
		while (f < TRAP_FRAMES)
		{
			if (game->trap.frames[f])
			{
				game->trap.frames[f]->enabled = false;
				i = 0;
				while (i < game->trap.frames[f]->count)
				{
					if (game->trap.frames[f]->instances)
						game->trap.frames[f]->instances[i].enabled = false;
					i++;
				}
			}
			f++;
		}
	}
}
