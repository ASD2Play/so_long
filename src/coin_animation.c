/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coin_animation.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 03:43:28 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:03:55 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Coin animation system.
 * Manages the frame-by-frame animation of regular and gold coins.
 * Implements a time-based animation system that updates coin frames
 * at a consistent rate, handles frame transitions, and maintains
 * proper visibility states for collected and uncollected coins.
 * Supports position-specific animation updates for multiple coin instances.
 */

static void	get_frame_images(t_game *game, int current, int next, int i)
{
	game->coin.temp_frames.current = NULL;
	game->coin.temp_frames.next = NULL;
	if (game->coin.is_gold[i])
	{
		game->coin.temp_frames.current = game->coin.gold_images[current];
		game->coin.temp_frames.next = game->coin.gold_images[next];
	}
	else
	{
		game->coin.temp_frames.current = game->coin.images[current];
		game->coin.temp_frames.next = game->coin.images[next];
	}
}

static int	is_coin_at_position(mlx_image_t *img, int inst_idx,
		t_game *game, int coin_idx)
{
	return (img->instances[inst_idx].x == game->coin.positions_x[coin_idx]
		&& img->instances[inst_idx].y == game->coin.positions_y[coin_idx]);
}

static void	update_coin_frame(t_game *game, int current, int next, int i)
{
	uint32_t	inst;

	get_frame_images(game, current, next, i);
	if (game->coin.temp_frames.current && game->coin.temp_frames.next)
	{
		game->coin.temp_frames.current->enabled = false;
		game->coin.temp_frames.next->enabled = true;
		inst = 0;
		while (inst < game->coin.temp_frames.current->count)
		{
			if (is_coin_at_position(game->coin.temp_frames.current,
					inst, game, i))
			{
				game->coin.temp_frames.current->instances[inst].enabled = false;
				if (inst < game->coin.temp_frames.next->count)
					game->coin.temp_frames.next->instances[inst].enabled = true;
				break ;
			}
			inst++;
		}
	}
}

void	update_coin_animation(void *param)
{
	t_game	*game;
	double	current_time;
	int		current_frame;
	int		next_frame;
	int		i;

	game = (t_game *)param;
	if (!game || !game->game_started || game->game_over)
		return ;
	current_time = mlx_get_time();
	if (current_time - game->coin.last_time >= COIN_ANIM_SPEED)
	{
		current_frame = game->coin.frame_current;
		next_frame = (current_frame + 1) % COIN_FRAMES;
		i = 0;
		while (i < game->coin.coin_count)
		{
			if (!game->coin.collected[i])
				update_coin_frame(game, current_frame, next_frame, i);
			i++;
		}
		game->coin.frame_current = next_frame;
		game->coin.last_time = current_time;
	}
}
