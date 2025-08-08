/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/21 10:34:08 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/24 14:00:57 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

/* Standard libraries */
# include <fcntl.h>
# include <math.h>
# include <MLX42/MLX42.h>
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <stdarg.h>
# include <unistd.h>
# include "get_next_line.h"

/* Map file paths */
# define MAP1_PATH "maps/map1.ber"
# define MAP2_PATH "maps/map2.ber"

/* Map and window dimensions */
# define TILE_SIZE 32
# define MAX_MAP_WIDTH 85
# define MAX_MAP_HEIGHT 53
# define MAX_WALLS 4505
# define MAX_WALL_TEXTURES 4
# define WINDOW_WIDTH 2720
# define WINDOW_HEIGHT 1696

/* Z-index layer definitions */
# define BACKGROUND_Z 0
# define WALL_Z 1
# define COIN_Z 5
# define TRAP_Z 4
# define FIRE_Z 5
# define FIREBALL_Z 6
# define EXIT_Z 3
# define PLAYER_Z 10
# define SCREEN_Z 50
# define TEXT_Z 51
# define HUD_Z 60

/* Player constants */
# define PLAYER_WIDTH 64
# define PLAYER_HEIGHT 96
# define PLAYER_PATH "assets/player/"
# define MOVE_SPEED 5
# define IDLE_PATH "assets/player/"
# define RUN_PATH "assets/player/"
# define MOVEMENT_DELAY 0.1

/* Direction constants */
# define UP 0
# define DOWN 1
# define LEFT 2
# define RIGHT 3

/* Player state constants */
# define STATE_IDLE 0
# define STATE_RUNNING 1
# define STATE_DIE 2
# define STATE_COMPLETE 3
# define STATE_TRANSITION 4

/* Animation constants */
# define ANIM_SPEED 0.1
# define RUN_ANIM_SPEED 0.08
# define IDLE_ANIM_SPEED 0.1
# define IDLE_FRAMES 10
# define RUN_FRAMES 10
# define DIE_FRAMES 10
# define DEATH_DURATION 1.0
# define RESPAWN_TIME 2.0

/* Coin constants */
# define COIN_FRAMES 8
# define COIN_SIZE 32
# define COIN_ANIM_SPEED 0.1
# define MAX_COINS 500
# define COIN_VALUE_NORMAL 1
# define COIN_VALUE_GOLD 10
# define COIN_PATH "assets/images/coin.png"
# define GOLD_COIN_PATH "assets/images/coin_gold.png"

/* Trap constants */
# define TRAP_FRAMES 6
# define TRAP_SIZE 328
# define TRAP_ANIM_SPEED 0.50
# define MAX_TRAPS 100
# define TRAP_PATH "assets/trap/trap"

/* Fire constants */
# define FIRE_FRAMES 5
# define FIRE_SIZE 64
# define FIRE_ANIM_SPEED 0.1
# define MAX_FIRES 100
# define FIRE_PATH "assets/fire/fire"
# define FIRE_CYCLE_DURATION 3.0

/* Exit constants */
# define EXIT_FRAMES 10
# define EXIT_SIZE 32
# define EXIT_ANIM_SPEED 0.2
# define EXIT_PATH "assets/exit/exit"

/* Level and transition constants */
# define CURRENT_LEVEL 1
# define LEVEL2_IMAGE "assets/images/level2.png"
# define TRANSITION_ACTIVE 1
# define TRANSITION_COMPLETE 2
# define TRANSITION_DELAY 0.01
# define TRANSITION_SPEED_MAP1_TO_MAP2 0.01
# define TRANSITION_SPEED_TO_GAMEOVER 0.01

/* Fireball constants */
# define FIREBALL_FRAMES 9
# define FIREBALL_SIZE 32
# define FIREBALL_SPEED 16
# define MAX_FIREBALLS 100
# define FIREBALL_PATH "assets/fireball/fireball"
# define FIREBALL_ANIM_SPEED 0.1
# define FIREBALL_WALL_DELAY 2.0

/* UI constants */
# define SPLASH_PATH "assets/images/game_start.png"

/* Collision constants */
# define COLLISION_AREA_X 16
# define COLLISION_AREA_Y 16
# define TRAP_COLLISION_X 32
# define TRAP_COLLISION_Y 32
# define FIRE_COLLISION_X 32
# define FIRE_COLLISION_Y 32

/* Game mechanics constants */
# define INITIAL_LIVES 3
# define SCORE_PER_COIN 1
# define SCORE_PER_GOLD_COIN 10
# define BONUS_LIFE_SCORE 5000

/* Texture information structure */
typedef struct s_texture_info
{
	unsigned int	width;
	unsigned int	height;
	unsigned int	offset_x;
	unsigned int	size;
}	t_texture_info;

/* Player structure - stores animation frames and state */
typedef struct s_player
{
	mlx_image_t	*idle[IDLE_FRAMES];
	mlx_image_t	*run_right[RUN_FRAMES];
	mlx_image_t	*run_left[RUN_FRAMES];
	mlx_image_t	*die[DIE_FRAMES];
	int			frame;
	int			x;
	int			y;
	int			state;
	int			moves_count;
	double		last_update;
	int			direction;
	bool		is_moving;
	double		death_timer;
}	t_player;

/* Map structure - stores grid and map properties */
typedef struct s_map
{
	char			**grid;
	int				width;
	int				height;
	int				collectibles;
	mlx_texture_t	*wall_textures[MAX_WALL_TEXTURES];
	mlx_image_t		*wall_images[MAX_WALL_TEXTURES];
	int				wall_count;
	int				player_start_x;
	int				player_start_y;
	int				exit_x;
	int				exit_y;
}	t_map;

/* Text display structure */
typedef struct s_text
{
	bool		hud_enabled;
	char		counter_str[50];
	mlx_image_t	*title_display;
	mlx_image_t	*counter_display;
	mlx_image_t	*score_confirmation;
	mlx_image_t	*start_instruction;
	mlx_image_t	*background;
}	t_text;

/* Exit structure - manages level exit */
typedef struct s_exit
{
	int			x;
	int			y;
	bool		is_active;
	mlx_image_t	*images[EXIT_FRAMES];
	int			frame_current;
	double		last_time;
	bool		collision_detected;
}	t_exit;

/* Coin structure - manages collectibles */
typedef struct s_coin
{
	mlx_texture_t	*texture;
	mlx_texture_t	*gold_texture;
	mlx_image_t		*images[COIN_FRAMES];
	mlx_image_t		*gold_images[COIN_FRAMES];
	int				positions_x[MAX_COINS];
	int				positions_y[MAX_COINS];
	bool			is_gold[MAX_COINS];
	bool			collected[MAX_COINS];
	int				coin_count;
	int				frame_current;
	double			last_time;
	struct s_frame
	{
		mlx_image_t	*current;
		mlx_image_t	*next;
	}	temp_frames;
}	t_coin;

/* Trap structure - manages hazards */
typedef struct s_trap
{
	mlx_image_t	*frames[TRAP_FRAMES];
	int			frame_current;
	double		last_update;
	int			positions_x[MAX_TRAPS];
	int			positions_y[MAX_TRAPS];
	int			trap_count;
	bool		is_active;
	double		cycle_timer;
	bool		is_visible;
}	t_trap;

/* Fire structure - manages fire hazards */
typedef struct s_fire
{
	mlx_texture_t	*texture;
	mlx_image_t		*images[MAX_FIRES];
	int				frame_current;
	double			last_update;
	int				positions_x[MAX_FIRES];
	int				positions_y[MAX_FIRES];
	int				fire_count;
	bool			is_active;
	double			visibility_timer;
	bool			is_visible;
}	t_fire;

/* Transition structure - manages level transitions */
typedef struct s_transition
{
	mlx_texture_t	*texture;
	mlx_image_t		*image;
	bool			is_active;
	double			duration;
	double			start_time;
}	t_transition;

/* Fireball structure - manages moving hazards */
typedef struct s_fireball
{
	mlx_texture_t	*texture;
	mlx_image_t		*images[MAX_FIREBALLS];
	int				frame_current;
	double			last_update;
	int				positions_x[MAX_FIREBALLS];
	int				positions_y[MAX_FIREBALLS];
	int				start_x[MAX_FIREBALLS];
	int				end_x[MAX_FIREBALLS];
	int				fireball_count;
	bool			is_active;
	double			wall_delay_start[MAX_FIREBALLS];
}	t_fireball;

/* Splash screen structure */
typedef struct s_splash
{
	mlx_image_t	*image;
	bool		is_active;
}	t_splash;

/* Background structure */
typedef struct s_background
{
	mlx_image_t	*image;
	int			current_level;
}	t_background;

/* Game screens structure */
typedef struct s_screens
{
	mlx_image_t	*game_over;
	mlx_image_t	*start_screen;
}	t_screens;

/* Point structure - simple x,y coordinates */
typedef struct s_point
{
	int	x;
	int	y;
}	t_point;

/* Map dimensions structure */
typedef struct s_map_dims
{
	int	width;
	int	height;
}	t_map_dims;

/* Main game structure - contains all game components */
typedef struct s_game
{
	mlx_t			*mlx;
	t_player		player;
	t_map			map;
	t_coin			coin;
	t_trap			trap;
	t_fire			fire;
	t_exit			exit;
	t_transition	transition;
	t_background	background;
	t_fireball		fireball;
	t_splash		splash;
	t_text			text;
	t_screens		screens;
	mlx_texture_t	*background_texture;
	int				coins_collected;
	int				gold_coins_collected;
	int				total_score;
	int				moves_count;
	int				current_level;
	int				current_coin_index;
	bool			game_over;
	bool			changing_level;
	bool			needs_next_map;
	bool			transition_active;
	bool			game_started;
	bool			exit_requested;
	double			transition_timer;
	double			game_end_time;
	mlx_image_t		*final_image;
	int				lives;
	int				score;
	int				high_score;
	mlx_image_t		*lives_display;
	mlx_image_t		*score_display;
}	t_game;

/* Game initialization functions */
int		init_game(t_game *game, char *map_file);
int		init_player(t_game *game);
int		init_walls(t_game *game);
int		init_coins(t_game *game, int level);
int		init_fire(t_game *game);
int		init_trap(t_game *game);
int		init_exit(t_game *game);
int		init_text(t_game *game);
int		init_fireball(t_game *game);
int		init_background(t_game *game, int level);
int		init_splash_screen(t_game *game);
bool	init_map(t_game *game, char *map_file);
int		load_walls(t_game *game);
int		init_game_hooks(t_game *game);
int		init_game_components(t_game *game);
int		init_game_components_part1(t_game *game);
int		init_game_components_part2(t_game *game);
int		init_game_components_part3(t_game *game);
void	init_game_states(t_game *game, char *map_file);
void	init_map_counters(t_game *game);
void	init_coin_variables(t_game *game);
void	init_fireball_position(t_game *game, int x, int y);
int		find_and_init_fireballs(t_game *game);

/* Game update functions */
void	update_game(void *param);
void	update_game_state(t_game *game);
void	update_player_animation(void *param);
void	update_coin_animation(void *param);
void	update_trap_animation(void *param);
void	update_fire_animation(void *param);
void	update_fireball_animation(void *param);
void	update_exit_animation(void *param);
void	update_coin(t_coin *coin, bool is_gold);
void	update_fireball(t_fireball *fireball, int index);
void	update_trap_state(t_game *game);
void	update_coin_counter(t_game *game);
void	update_score_display(t_game *game);
void	update_hud(t_game *game);
void	display_score(t_game *game);
void	update_background(void *param);
void	update_game_over_state(void *param);
void	update_fire(t_fire *fire);
void	update_fireball_frame(t_game *game, int index);
void	update_fireball_positions(t_game *game);
void	update_single_fireball(t_game *game, int index);
void	update_fire_instance_visibility(t_game *game, int i);
void	update_game_elements(t_game *game);
void	update_title_screen(t_game *game);
void	update_animations(t_game *game);
void	update_frame_visibility(t_game *game, int next_frame);
void	update_player_animation_state(t_game *game, int dx, int dy);
void	update_player_direction(t_game *game, int dx);
void	update_score_and_hud(t_game *game, int index);
void	update_animations_for_map2(t_game *game);

/* Collision detection functions */
bool	check_collision(t_game *game, int x, int y);
void	check_coin_collection(t_game *game);
void	check_trap_collision(t_game *game);
void	check_fire_collision(t_game *game);
void	check_fireball_collision(t_game *game);
void	check_game_state(t_game *game);
void	check_all_collisions(void *param);
void	check_player_death_state(t_game *game);
void	check_animation_update_condition(t_game *game, double current_time,
			bool *should_update);
bool	is_player_at_exit(t_game *game);
bool	is_player_colliding_with_fireball(t_game *game, int index);

/* Handler functions */
void	handle_exit_collision(t_game *game);
void	handle_exit_activation(t_game *game);
void	handle_player_death(t_game *game);
void	handle_movement(void *param);
void	handle_gold_coin_collection(t_game *game, int index);
void	handle_normal_coin_collection(t_game *game, int index);
void	handle_keys(void *param);
void	handle_trap_collision(t_game *game);
void	handle_fire_collision(t_game *game);
void	handle_fireball_collision(t_game *game);
void	handle_map2_completion(t_game *game);
void	handle_player_respawn(t_game *game, double current_time);
void	handle_game_over(t_game *game);
void	handle_gameplay(t_game *game);
void	handle_animation_update(t_game *game, double current_time);
void	my_keyhook(mlx_key_data_t keydata, void *param);
void	ft_game_state_hook(void *param);

/* Render functions */
bool	render_walls(t_game *game);
void	render_trap(t_game *game);
bool	place_wall(t_game *game, int x, int y, int wall_index);

/* Player functions */
void	move_player(t_game *game, int dx, int dy);
void	disable_player_sprites(t_game *game, int *new_x, int *new_y);
void	disable_player_sprites_simple(t_game *game);
void	disable_player_animations(t_game *game);
void	disable_all_player_frames(t_game *game);
void	disable_player_sprites_part1(t_game *game);
void	disable_player_run_sprites(t_game *game);
void	disable_player_die_sprites(t_game *game);
void	enable_idle_frame(t_game *game, int frame);
void	enable_run_frame(t_game *game, int frame);
void	show_current_frame(t_game *game);
void	free_player_sprites(t_game *game);

/* Loading functions */
void	load_start_screen(t_game *game);
void	load_game_over_screen(t_game *game);
int		load_animation_frames(t_game *game, mlx_image_t **frames,
			const char *base_path, int num_frames);
int		load_frames_part1(t_game *game, mlx_image_t **frames,
			const char *base_path, int num_frames);
int		load_die_frames(t_game *game);
int		load_idle_frames(t_game *game);
int		load_run_frames(t_game *game);
int		load_coin_textures(t_game *game);
int		create_coin_images(t_game *game);
int		fill_coin_image_pixels(t_game *game);
int		add_coin_to_window(t_game *game, int index);
int		place_coins_on_map(t_game *game);
bool	load_map(t_game *game, const char *map_path);
bool	load_and_init_map2(t_game *game);
bool	init_map2_components(t_game *game);
bool	add_fireball_frame_to_window(t_game *game, int frame, int x, int y);

/* Map functions */
bool	read_map(t_game *game, char *file);
void	print_map(t_game *game);
bool	validate_map(t_game *game);
bool	validate_map_dimensions(t_game *game);
bool	validate_map_walls(t_game *game);
bool	process_map_line(t_game *game, char *line, int y);
bool	check_map_accessibility(char **grid, int height, int width);
t_point	find_player_start(char **grid, int height, int width);
int		find_wall_end(t_game *game, int start_x, int y);
bool	handle_invalid_start(char **copy, int height);
void	free_map_copy(char **copy, int height);

/* Cleanup functions */
void	cleanup_game(t_game *game);
void	cleanup_coins(t_game *game);
void	cleanup_fire(t_game *game);
void	cleanup_traps(t_game *game);
void	cleanup_exit(t_game *game);
void	cleanup_fireball(t_game *game);
void	cleanup_text(t_game *game);
void	cleanup_map(t_game *game);
void	cleanup_before_next_level(t_game *game);
void	cleanup_previous_state(t_game *game);
void	free_walls(t_game *game);
void	free_map(t_game *game);
void	close_game(void *param);
void	clean_fireballs_for_transition(t_game *game);
void	reset_game_state_for_next_level(t_game *game);
void	reset_fireball_position(t_game *game, int index);

/* UI functions */
void	create_hud_text_displays(t_game *game);
void	create_confirmation_text(t_game *game);
void	wait_and_load_next_map(void *param);
void	disable_game_elements(t_game *game);
void	hide_player_elements(t_game *game);
void	hide_collectibles(t_game *game);
void	hide_hazards(t_game *game);
void	hide_hud(t_game *game);
void	disable_collected_coin(t_game *game, int index);
void	disable_coin_sprites(t_game *game);
void	disable_trap_sprites(t_game *game);

/* Utility functions */
bool	file_exists_and_is_readable(char *file_path);
int		ft_strncmp(const char *s1, const char *s2, size_t n);
char	*ft_strrchr(const char *s, int c);
char	*get_background_path(int level);
bool	check_file_validity(char *file_path);
void	copy_fire_pixels(uint32_t *dst, uint32_t *src, t_texture_info *info);
int		ft_snprintf(char *str, size_t size, const char *format, ...);
int		ft_printf(const char *format, ...);
void	*ft_memset(void *b, int c, size_t len);
int		get_next_frame(t_game *game);

/* Wrapper functions for initialization */
int		walls_init_wrapper(t_game *game, int level);
int		trap_init_wrapper(t_game *game, int level);
int		fire_init_wrapper(t_game *game, int level);
int		fireball_init_wrapper(t_game *game, int level);
int		exit_init_wrapper(t_game *game, int level);
int		player_init_wrapper(t_game *game, int level);
int		text_init_wrapper(t_game *game, int level);

/* File validation functions */
bool	check_file_extension(char *filename, char *extension);
bool	validate_map_accessibility(t_game *game);
void	free_map_copy(char **copy, int height);

#endif
