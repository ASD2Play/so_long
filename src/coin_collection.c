/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coin_collection.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 03:42:52 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:04:30 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Coin collection handling functions.
 * Manages the visual and gameplay effects when coins are collected.
 * Handles disabling collected coin sprites across all animation frames,
 * updates the player's score based on coin type (regular or gold),
 * and refreshes the HUD display to reflect the new score.
 */

static mlx_image_t	*get_coin_image_for_index(t_game *game, int frame,
					int index)
{
	if (game->coin.is_gold[index])
		return (game->coin.gold_images[frame]);
	return (game->coin.images[frame]);
}

static int	is_coin_at_position(mlx_image_t *img, int inst_idx,
				t_game *game, int coin_idx)
{
	return (img->instances[inst_idx].x == game->coin.positions_x[coin_idx]
		&& img->instances[inst_idx].y == game->coin.positions_y[coin_idx]);
}

void	disable_collected_coin(t_game *game, int index)
{
	int			frame;
	mlx_image_t	*img;
	uint32_t	inst;

	frame = 0;
	while (frame < COIN_FRAMES)
	{
		img = get_coin_image_for_index(game, frame, index);
		if (img)
		{
			inst = 0;
			while (inst < img->count)
			{
				if (is_coin_at_position(img, inst, game, index))
					img->instances[inst].enabled = false;
				inst++;
			}
		}
		frame++;
	}
}

void	update_score_and_hud(t_game *game, int index)
{
	if (game->coin.is_gold[index])
		game->score += 10;
	else
		game->score += 1;
	if (game->score_display)
		update_hud(game);
}
