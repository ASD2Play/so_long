/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fire_init.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 16:08:19 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:21:33 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Fire hazard initialization system.
 * Handles the setup and placement of fire trap elements in the game world.
 * Manages fire texture loading, image creation, 
 * strategic placement based on map design,
 * and initialization of fire animation properties (timing, visibility, state).
 * Configures animation loop hooks for continuous fire animation updates
 * and implements proper resource allocation for multiple fire instances.
 */

static int	init_fire_properties(t_game *game, const char *fire_path)
{
	game->fire.texture = mlx_load_png(fire_path);
	if (!game->fire.texture)
		return (0);
	game->fire.frame_current = 0;
	game->fire.last_update = mlx_get_time();
	game->fire.fire_count = 0;
	game->fire.is_active = 1;
	game->fire.visibility_timer = mlx_get_time();
	game->fire.is_visible = 1;
	return (1);
}

static int	create_fire_image(t_game *game, int x, int y)
{
	int	screen_x;
	int	screen_y;

	if (game->fire.fire_count >= MAX_FIRES)
		return (1);
	game->fire.images[game->fire.fire_count] = mlx_new_image(
			game->mlx, FIRE_SIZE, FIRE_SIZE);
	if (!game->fire.images[game->fire.fire_count])
		return (0);
	screen_x = x * TILE_SIZE;
	screen_y = y * TILE_SIZE;
	if (mlx_image_to_window(game->mlx,
			game->fire.images[game->fire.fire_count],
			screen_x, screen_y) < 0)
		return (0);
	game->fire.positions_x[game->fire.fire_count] = screen_x;
	game->fire.positions_y[game->fire.fire_count] = screen_y;
	game->fire.fire_count++;
	return (1);
}

static int	place_fires(t_game *game)
{
	int	y;
	int	x;

	y = 0;
	while (y < game->map.height)
	{
		x = 0;
		while (x < game->map.width)
		{
			if (game->map.grid[y][x] == 'F')
			{
				if (!create_fire_image(game, x, y))
					return (0);
			}
			x++;
		}
		y++;
	}
	return (1);
}

int	init_fire(t_game *game)
{
	const char	*fire_path;

	fire_path = "assets/fire/fire.png";
	if (!init_fire_properties(game, fire_path))
		return (0);
	if (!place_fires(game))
		return (0);
	mlx_loop_hook(game->mlx, &update_fire_animation, game);
	update_fire(&game->fire);
	return (1);
}
