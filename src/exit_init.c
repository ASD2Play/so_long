/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_init.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 13:15:39 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:18:21 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Exit portal initialization system.
 * Handles the setup and configuration of the level exit portal.
 * Locates the exit position from the map grid, loads exit animation textures,
 * creates and positions exit portal images in the game window,
 * and initializes exit state variables for proper animation and interaction.
 * Ensures the exit portal is correctly positioned and visually represented.
 */

static int	find_exit_position(t_game *game)
{
	int	i;
	int	j;

	i = 0;
	while (i < game->map.height)
	{
		j = 0;
		while (j < game->map.width)
		{
			if (game->map.grid[i][j] == 'E')
			{
				game->exit.x = j * TILE_SIZE;
				game->exit.y = i * TILE_SIZE;
				return (1);
			}
			j++;
		}
		i++;
	}
	return (0);
}

static int	load_exit_textures(t_game *game)
{
	int				i;
	mlx_texture_t	*texture;
	char			filename[100];

	i = 0;
	while (i < EXIT_FRAMES)
	{
		game->exit.images[i] = NULL;
		snprintf(filename, sizeof(filename), "assets/exit/exit%d.png", i + 1);
		texture = mlx_load_png(filename);
		if (!texture)
			return (0);
		game->exit.images[i] = mlx_texture_to_image(game->mlx, texture);
		mlx_delete_texture(texture);
		if (!game->exit.images[i])
			return (0);
		if (mlx_image_to_window(game->mlx, game->exit.images[i],
				game->exit.x, game->exit.y) < 0)
			return (0);
		game->exit.images[i]->instances[0].enabled = false;
		game->exit.images[i]->instances[0].z = EXIT_Z;
		i++;
	}
	return (1);
}

int	init_exit(t_game *game)
{
	if (!game || !game->mlx)
		return (0);
	game->exit.frame_current = 0;
	game->exit.is_active = false;
	game->exit.last_time = mlx_get_time();
	game->exit.x = -1;
	game->exit.y = -1;
	game->exit.collision_detected = false;
	if (!find_exit_position(game))
		return (0);
	if (!load_exit_textures(game))
		return (0);
	if (game->exit.images[0])
		game->exit.images[0]->instances[0].enabled = true;
	return (1);
}
