/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fire_update_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 16:28:43 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:22:24 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Fire animation pixel processing system.
 * Implements low-level pixel manipulation for fire animation frames.
 * Handles precise pixel copying from source texture to destination images,
 * manages frame extraction from sprite sheet based on current animation state,
 * processes pixel data row by row with boundary checking for safety,
 * and ensures proper z-index for rendering order.
 */

static void	set_pixel(uint32_t *dst, uint32_t *src, unsigned int dest_idx,
				unsigned int src_idx)
{
	dst[dest_idx] = src[src_idx];
}

static void	process_pixel_row(t_fire *fire, int i, unsigned int offset_x,
				unsigned int y)
{
	const unsigned int	frame_size = FIRE_SIZE;
	uint32_t			*dst_pixels;
	uint32_t			*src_pixels;
	unsigned int		x;

	dst_pixels = (uint32_t *)fire->images[i]->pixels;
	src_pixels = (uint32_t *)fire->texture->pixels;
	x = 0;
	while (x < frame_size)
	{
		if ((y * frame_size + x) < (frame_size * frame_size)
			&& (y * fire->texture->width + (offset_x + x))
			< (fire->texture->width * fire->texture->height))
		{
			set_pixel(dst_pixels, src_pixels,
				y * frame_size + x,
				y * fire->texture->width + (offset_x + x));
		}
		x++;
	}
}

static void	update_fire_frame(t_fire *fire, int i, unsigned int offset_x)
{
	const unsigned int	frame_size = FIRE_SIZE;
	unsigned int		y;

	y = 0;
	while (y < frame_size)
	{
		process_pixel_row(fire, i, offset_x, y);
		y++;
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
		update_fire_frame(fire, i, offset_x);
		fire->images[i]->instances[0].z = FIRE_Z;
		i++;
	}
}
