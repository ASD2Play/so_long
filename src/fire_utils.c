/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fire_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 00:39:13 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:23:41 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Fire hazard system core functions.
 * Provides comprehensive management of fire trap elements in the game.
 * Implements pixel-level texture manipulation for fire animation frames,
 * handles visibility toggling with debug output for troubleshooting,
 * manages collision detection between player and fire elements,
 * and ensures proper z-index and boundary checking during rendering.
 * Includes optimized pixel copying with structured parameter passing.
 */

void	update_fire_instance_visibility(t_game *game, int i)
{
	if (game->fire.images[i])
	{
		game->fire.images[i]->enabled = game->fire.is_visible;
		game->fire.images[i]->instances[0].enabled = game->fire.is_visible;
		printf("Fire %d: enabled=%d, instance enabled=%d\n", i,
			game->fire.images[i]->enabled,
			game->fire.images[i]->instances[0].enabled);
	}
}

void	update_fire(t_fire *fire)
{
	const unsigned int	frame_size = FIRE_SIZE;
	unsigned int		offset_x;
	int					i;

	if (!fire->texture)
		return ;
	offset_x = fire->frame_current * frame_size;
	if (offset_x + frame_size > fire->texture->width)
		return ;
	i = 0;
	while (i < fire->fire_count)
	{
		if (!fire->images[i])
		{
			i++;
			continue ;
		}
		update_fire_pixels(fire, i, offset_x, frame_size);
		fire->images[i]->instances[0].z = FIRE_Z;
		i++;
	}
}

void	update_fire_pixels(t_fire *fire, int i, unsigned int offset_x,
		unsigned int frame_size)
{
	uint32_t		*dst_pixels;
	uint32_t		*src_pixels;
	t_texture_info	info;

	dst_pixels = (uint32_t *)fire->images[i]->pixels;
	src_pixels = (uint32_t *)fire->texture->pixels;
	info.offset_x = offset_x;
	info.size = frame_size;
	info.width = fire->texture->width;
	info.height = fire->texture->height;
	copy_fire_pixels(dst_pixels, src_pixels, &info);
}

void	copy_fire_pixels(uint32_t *dst, uint32_t *src, t_texture_info *info)
{
	unsigned int	x;
	unsigned int	y;
	unsigned int	dest;
	unsigned int	source;

	y = 0;
	while (y < info->size)
	{
		x = 0;
		while (x < info->size)
		{
			dest = y * info->size + x;
			source = y * info->width + (info->offset_x + x);
			if (dest < (info->size * info->size)
				&& source < (info->width * info->height))
				dst[dest] = src[source];
			x++;
		}
		y++;
	}
}

void	check_fire_collision(t_game *game)
{
	int	player_coords[4];
	int	i;

	if (!game || game->game_over)
		return ;
	if (game->player.state == STATE_DIE)
		return ;
	player_coords[0] = game->player.x;
	player_coords[1] = game->player.x + PLAYER_WIDTH;
	player_coords[2] = game->player.y;
	player_coords[3] = game->player.y + PLAYER_HEIGHT;
	i = 0;
	while (i < game->fire.fire_count)
	{
		if (game->fire.is_visible)
		{
			if (check_fire_player_collision(game, i, player_coords))
				return ;
		}
		i++;
	}
}
