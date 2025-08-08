/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   animation_update.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 11:41:15 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/03 11:58:19 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/*
 * Main gameplay handler.
 * Coordinates the core gameplay loop by updating game elements,
 * handling player movement, animations, coin collection,
 * checking game state and processing all collision events.
 * Also manages level completion through the exit portal when active.
 */

void	handle_gameplay(t_game *game)
{
	update_game_elements(game);
	handle_movement(game);
	update_animations(game);
	check_coin_collection(game);
	check_game_state(game);
	check_all_collisions(game);
	if (game->exit.is_active && !game->game_over)
		handle_exit_collision(game);
}
