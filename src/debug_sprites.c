/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   debug_sprites.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/23 02:03:44 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 12:10:18 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Sprite debugging system.
 * Provides diagnostic tools for verifying sprite loading and initialization.
 * Implements detailed reporting of sprite loading status for player animations
 * (idle, run right, run left), validates critical sprite resources,
 * and generates comprehensive diagnostic output for troubleshooting.
 * Helps identify missing or corrupted sprite assets during development.
 */

void	debug_sprite_loading(t_game *game);

void	validate_sprite_load(t_game *game, mlx_image_t *sprite,
		const char *name)
{
	if (!sprite)
	{
		printf("Critical failure: Sprite %s not loaded\n", name);
		debug_sprite_loading(game);
		exit(1);
	}
}

static void	debug_idle_sprites(t_game *game, int *total_loaded)
{
	int	idle_count;
	int	i;

	printf("\n[IDLE SPRITES] - Expected total: %d\n", IDLE_FRAMES);
	idle_count = 0;
	i = 0;
	while (i < IDLE_FRAMES)
	{
		if (game->player.idle[i])
		{
			printf("✓ idle%d.png [%p]\n", i, game->player.idle[i]);
			idle_count++;
		}
		else
			printf("✗ idle%d.png not loaded\n", i);
		i++;
	}
	printf("Status: %d/%d loaded\n", idle_count, IDLE_FRAMES);
	*total_loaded += idle_count;
}

static void	debug_run_right_sprites(t_game *game, int *total_loaded)
{
	int	run_right_count;
	int	i;

	printf("\n[RUN RIGHT SPRITES] - Expected total: %d\n", RUN_FRAMES);
	run_right_count = 0;
	i = 0;
	while (i < RUN_FRAMES)
	{
		if (game->player.run_right[i])
		{
			printf("✓ run%d_right.png [%p]\n", i, game->player.run_right[i]);
			run_right_count++;
		}
		else
			printf("✗ run%d_right.png not loaded\n", i);
		i++;
	}
	printf("Status: %d/%d loaded\n", run_right_count, RUN_FRAMES);
	*total_loaded += run_right_count;
}

static void	debug_run_left_sprites(t_game *game, int *total_loaded)
{
	int	run_left_count;
	int	i;

	printf("\n[RUN LEFT SPRITES] - Expected total: %d\n", RUN_FRAMES);
	run_left_count = 0;
	i = 0;
	while (i < RUN_FRAMES)
	{
		if (game->player.run_left[i])
		{
			printf("✓ run%d_left.png [%p]\n", i, game->player.run_left[i]);
			run_left_count++;
		}
		else
			printf("✗ run%d_left.png not loaded\n", i);
		i++;
	}
	printf("Status: %d/%d loaded\n", run_left_count, RUN_FRAMES);
	*total_loaded += run_left_count;
}

void	debug_sprite_loading(t_game *game)
{
	int		total_loaded;
	char	*mlx_status;

	if (game->mlx)
		mlx_status = "Initialized";
	else
		mlx_status = "Not initialized";
	printf("\n=== SPRITE DIAGNOSTIC ===\n");
	printf("MLX Status: %s\n", mlx_status);
	printf("Player Position: (%d, %d)\n", game->player.x, game->player.y);
	total_loaded = 0;
	debug_idle_sprites(game, &total_loaded);
	debug_run_right_sprites(game, &total_loaded);
	debug_run_left_sprites(game, &total_loaded);
	printf("\n=== SUMMARY ===\n");
	printf("Total sprites loaded: %d/%d\n",
		total_loaded, IDLE_FRAMES + RUN_FRAMES * 2);
	printf("==================\n\n");
}
