/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_background.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/02 00:27:24 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:29:35 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Background initialization system.
 * Manages the loading and display of level background images.
 * Implements texture validation, loading from appropriate path based on level,
 * conversion to displayable image, proper z-index assignment for layering,
 * and cleanup of temporary resources after successful initialization.
 * Includes error handling for file access and resource creation failures.
 * Note: Some utility functions have been moved to background_utils.c
 */

char	*get_background_path(int level);
bool	check_file_validity(char *file_path);
void	update_background(void *param);

static bool	validate_and_load_texture(t_game *game, int level)
{
	char			*file_path;
	mlx_texture_t	*texture;

	if (!game || !game->mlx)
		return (false);
	file_path = get_background_path(level);
	if (!check_file_validity(file_path))
		return (false);
	texture = mlx_load_png(file_path);
	if (!texture)
	{
		printf("Error\nFailed to load PNG texture: %s\n", file_path);
		return (false);
	}
	game->background_texture = texture;
	if (game->current_level >= 0)
		printf("Background texture loaded: %s\n", file_path);
	return (true);
}

static bool	create_and_display_image(t_game *game)
{
	game->background.image = mlx_texture_to_image(game->mlx,
			game->background_texture);
	if (!game->background.image)
	{
		mlx_delete_texture(game->background_texture);
		return (false);
	}
	mlx_delete_texture(game->background_texture);
	if (mlx_image_to_window(game->mlx, game->background.image, 0, 0) < 0)
	{
		mlx_delete_image(game->mlx, game->background.image);
		return (false);
	}
	game->background.image->enabled = true;
	game->background.image->instances[0].z = BACKGROUND_Z;
	return (true);
}

int	init_background(t_game *game, int level)
{
	if (!validate_and_load_texture(game, level))
		return (0);
	if (!create_and_display_image(game))
		return (0);
	game->background.current_level = level;
	mlx_loop_hook(game->mlx, &update_background, game);
	return (1);
}
