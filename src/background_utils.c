/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   background_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 01:14:29 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 11:59:15 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Background management functions.
 * Handles the selection, validation and display of level
 * -specific background images.
 * Provides path selection based on level number, validates image files,
 * and updates the background rendering properties during gameplay.
 */

char	*get_background_path(int level)
{
	if (level == 0)
		return ("assets/images/background.png");
	else if (level == 1)
		return ("assets/images/background1.png");
	else if (level == 2)
		return ("assets/images/background2.png");
	else if (level == 3)
		return ("assets/images/background3.png");
	return (NULL);
}

bool	check_file_validity(char *file_path)
{
	char	*extension;

	if (!file_path || access(file_path, F_OK | R_OK) != 0)
	{
		printf("Error\nBackground image file not found: %s\n", file_path);
		return (false);
	}
	extension = ft_strrchr(file_path, '.');
	if (!(extension && ft_strncmp(extension, ".png", 5) == 0))
	{
		printf("Error\nUnsupported image format: %s\n", file_path);
		return (false);
	}
	return (true);
}

void	update_background(void *param)
{
	t_game	*game;

	game = param;
	if (!game || !game->background.image)
		return ;
	game->background.image->instances[0].z = BACKGROUND_Z;
	game->background.image->enabled = true;
}
