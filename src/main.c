/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/21 09:30:30 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/24 13:30:59 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

void	ft_game_state_hook(void *param);

static bool	initialize_game_structures(t_game *game, char *map_file)
{
	ft_memset(game, 0, sizeof(t_game));
	game->current_level = 1;
	game->player.x = -1;
	game->player.y = -1;
	if (!read_map(game, map_file))
	{
		ft_printf("Error\nFailed to read map file\n");
		return (false);
	}
	game->mlx = mlx_init(WINDOW_WIDTH, WINDOW_HEIGHT, "So Long", true);
	if (!game->mlx)
		return (false);
	return (true);
}

static void	register_game_hooks(t_game *game)
{
	mlx_loop_hook(game->mlx, &ft_game_state_hook, game);
	mlx_loop_hook(game->mlx, &update_player_animation, game);
	mlx_loop_hook(game->mlx, &update_coin_animation, game);
	mlx_loop_hook(game->mlx, &update_trap_animation, game);
	mlx_loop_hook(game->mlx, &update_fireball_animation, game);
	mlx_loop_hook(game->mlx, &handle_movement, game);
	mlx_loop_hook(game->mlx, &check_all_collisions, game);
	mlx_loop_hook(game->mlx, &update_exit_animation, game);
	mlx_loop_hook(game->mlx, &update_fire_animation, game);
	mlx_loop_hook(game->mlx, &update_game_over_state, game);
	mlx_key_hook(game->mlx, &my_keyhook, game);
	mlx_close_hook(game->mlx, &close_game, game);
}

static bool	validate_and_init(t_game *game, char **argv)
{
	if (!check_file_extension(argv[1], ".ber"))
	{
		ft_printf("Error\nInvalid file extension\n");
		return (false);
	}
	if (!initialize_game_structures(game, argv[1]))
	{
		cleanup_game(game);
		return (false);
	}
	if (!init_game(game, argv[1]))
	{
		cleanup_game(game);
		return (false);
	}
	return (true);
}

int	main(int argc, char **argv)
{
	t_game	game;

	if (argc != 2)
	{
		ft_printf("Error\nUsage: ./so_long <map.ber>\n");
		return (EXIT_FAILURE);
	}
	if (!validate_and_init(&game, argv))
		return (EXIT_FAILURE);
	register_game_hooks(&game);
	mlx_set_setting(MLX_STRETCH_IMAGE, true);
	game.game_started = false;
	mlx_loop(game.mlx);
	cleanup_game(&game);
	return (EXIT_SUCCESS);
}
