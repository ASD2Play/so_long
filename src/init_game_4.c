/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_game_4.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alaindias <alaindias@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 14:33:00 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 14:04:45 by alaindias        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Component initialization wrapper system.
 * Provides a standardized interface for initializing game components.
 * Implements wrapper functions that abstract 
 * level-specific initialization details,
 * allowing for consistent component initialization across different game levels.
 * Separates initialization into logical groups for better resource management
 * and error handling, with critical components (walls, coins) distinguished
 * from non-critical ones (traps, text).
 * Enables modular component loading with appropriate error reporting.
 */

int	fireball_init_wrapper(t_game *game, int level)
{
	(void)level;
	return (init_fireball(game));
}

int	exit_init_wrapper(t_game *game, int level)
{
	(void)level;
	return (init_exit(game));
}

int	player_init_wrapper(t_game *game, int level)
{
	(void)level;
	return (init_player(game));
}

int	text_init_wrapper(t_game *game, int level)
{
	(void)level;
	return (init_text(game));
}

int	init_game_components_part1(t_game *game)
{
	if (!walls_init_wrapper(game, game->current_level))
	{
		ft_printf("Fatal error initializing: walls\n");
		return (0);
	}
	if (!init_coins(game, game->current_level))
	{
		ft_printf("Fatal error initializing: coins\n");
		return (0);
	}
	if (!trap_init_wrapper(game, game->current_level))
		ft_printf("Warning: Non-critical component failed: trap\n");
	return (1);
}
