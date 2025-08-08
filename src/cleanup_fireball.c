/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup_fireball.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 03:26:03 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:01:27 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Fireball cleanup functions.
 * Handles comprehensive resource deallocation for fireball projectiles.
 * Manages the cleanup of fireball textures, active fireball instances,
 * and additional fireball objects to prevent memory leaks.
 * Implements thorough instance cleanup by disabling and moving
 * instances off-screen before deletion.
 */

static void	cleanup_fireball_texture(t_game *game);
static void	cleanup_fireball_images(t_game *game);
static void	cleanup_additional_fireballs(t_game *game);

static void	cleanup_fireball_texture(t_game *game)
{
	if (game->fireball.texture)
	{
		mlx_delete_texture(game->fireball.texture);
		game->fireball.texture = NULL;
	}
}

static void	cleanup_fireball_images(t_game *game)
{
	int		i;
	int		j;

	i = 0;
	while (i < game->fireball.fireball_count)
	{
		if (game->fireball.images[i])
		{
			game->fireball.images[i]->enabled = false;
			j = 0;
			while (j < (int)game->fireball.images[i]->count)
			{
				game->fireball.images[i]->instances[j].enabled = false;
				game->fireball.images[i]->instances[j].x = -1000;
				game->fireball.images[i]->instances[j].y = -1000;
				j++;
			}
			mlx_delete_image(game->mlx, game->fireball.images[i]);
			game->fireball.images[i] = NULL;
		}
		i++;
	}
}

static void	cleanup_additional_fireballs(t_game *game)
{
	int	i;
	int	j;

	i = 0;
	while (i < MAX_FIREBALLS)
	{
		if (game->fireball.images[i])
		{
			game->fireball.images[i]->enabled = false;
			j = 0;
			while (j < (int)game->fireball.images[i]->count)
			{
				game->fireball.images[i]->instances[j].enabled = false;
				game->fireball.images[i]->instances[j].x = -2000;
				game->fireball.images[i]->instances[j].y = -2000;
				j++;
			}
			mlx_delete_image(game->mlx, game->fireball.images[i]);
			game->fireball.images[i] = NULL;
		}
		i++;
	}
}

void	cleanup_fireball(t_game *game)
{
	if (!game)
		return ;
	cleanup_fireball_texture(game);
	cleanup_fireball_images(game);
	cleanup_additional_fireballs(game);
	game->fireball.frame_current = 0;
	game->fireball.fireball_count = 0;
}
