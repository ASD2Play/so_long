/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fire.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/27 18:44:21 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:24:22 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Fire hazard initialization and animation system.
 * Provides comprehensive setup and management of fire trap elements.
 * Handles texture loading, image creation, map-based placement,
 * animation frame cycling, and periodic visibility toggling.
 * Implements detailed debugging output for development monitoring,
 * proper z-index management for rendering order, and efficient
 * animation loop hooks for continuous visual updates.
 */

int	init_fire(t_game *game)
{
	const char	*fire_path;
	int			x;
	int			y;
	int			screen_x;
	int			screen_y;

	fire_path = "assets/fire/fire.png";
	game->fire.texture = mlx_load_png(fire_path);
	if (!game->fire.texture)
		return (0);
	game->fire.frame_current = 0;
	game->fire.last_update = mlx_get_time();
	game->fire.fire_count = 0;
	game->fire.is_active = true;
	game->fire.visibility_timer = mlx_get_time();
	game->fire.is_visible = true;
	if (!init_fire_positions(game))
		return (0);
	mlx_loop_hook(game->mlx, &update_fire_animation, game);
	update_fire(&game->fire);
	printf("Total fires initialized: %d\n", game->fire.fire_count);
	return (1);
}

int	init_fire_positions(t_game *game)
{
	int	x;
	int	y;

	y = 0;
	while (y < game->map.height)
	{
		x = 0;
		while (x < game->map.width)
		{
			if (game->map.grid[y][x] == 'F')
			{
				if (game->fire.fire_count >= MAX_FIRES)
					return (1);
				if (!create_fire_image(game, x, y))
					return (0);
			}
			x++;
		}
		y++;
	}
	return (1);
}

int	create_fire_image(t_game *game, int x, int y)
{
	int	screen_x;
	int	screen_y;

	game->fire.images[game->fire.fire_count] = mlx_new_image(game->mlx,
			FIRE_SIZE, FIRE_SIZE);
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
	game->fire.images[game->fire.fire_count]->enabled = true;
	game->fire.images[game->fire.fire_count]->instances[0].enabled = true;
	game->fire.images[game->fire.fire_count]->instances[0].z = FIRE_Z;
	printf("Fire %d initialized at (%d,%d)\n",
		game->fire.fire_count, screen_x, screen_y);
	game->fire.fire_count++;
	return (1);
}

void	update_fire_animation(void *param)
{
	t_game	*game;
	double	current_time;

	game = param;
	current_time = mlx_get_time();
	if (current_time - game->fire.last_update >= FIRE_ANIM_SPEED)
	{
		game->fire.frame_current = (game->fire.frame_current + 1) % FIRE_FRAMES;
		update_fire(&game->fire);
		game->fire.last_update = current_time;
	}
	update_fire_visibility(game, current_time);
}

void	update_fire_visibility(t_game *game, double current_time)
{
	int			i;
	char		*visibility_str;

	if (current_time - game->fire.visibility_timer >= FIRE_CYCLE_DURATION)
	{
		if (game->fire.is_visible)
			game->fire.is_visible = false;
		else
			game->fire.is_visible = true;
		game->fire.visibility_timer = current_time;
		visibility_str = "INVISIBLE";
		if (game->fire.is_visible)
			visibility_str = "VISIBLE";
		printf("\n=== FIRE VISIBILITY CYCLE: %s ===\n", visibility_str);
		i = 0;
		while (i < game->fire.fire_count)
		{
			update_fire_instance_visibility(game, i);
			i++;
		}
	}
}
