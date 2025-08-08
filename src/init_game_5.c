/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_game_5.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alaindias <alaindias@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 14:33:00 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 14:06:27 by alaindias        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Game initialization functions.
 * Handles the initialization of all game components in a structured sequence.
 * Components are initialized in three phases to manage dependencies and
 * ensure proper error handling for critical vs. non-critical components.
 */

int	init_game_components_part2(t_game *game)
{
	if (!fire_init_wrapper(game, game->current_level))
		ft_printf("Warning: Non-critical component failed: fire\n");
	if (!fireball_init_wrapper(game, game->current_level))
		ft_printf("Warning: Non-critical component failed: fireball\n");
	if (!exit_init_wrapper(game, game->current_level))
		ft_printf("Warning: Non-critical component failed: exit\n");
	return (1);
}

int	init_game_components_part3(t_game *game)
{
	if (!player_init_wrapper(game, game->current_level))
	{
		ft_printf("Fatal error initializing: player\n");
		return (0);
	}
	if (!text_init_wrapper(game, game->current_level))
		ft_printf("Warning: Non-critical component failed: text\n");
	return (1);
}

int	init_game_components(t_game *game)
{
	ft_printf("Starting game components...\n");
	if (!init_game_components_part1(game))
		return (0);
	if (!init_game_components_part2(game))
		return (0);
	if (!init_game_components_part3(game))
		return (0);
	return (1);
}
