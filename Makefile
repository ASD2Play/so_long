# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: alasoare <alasoare@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/12/21 10:34:08 by alasoare          #+#    #+#              #
#    Updated: 2025/05/30 10:46:28 by alasoare         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = so_long

CC = cc
CFLAGS = -Wall -Wextra -Werror -g

# MLX42 Configuration
MLX_DIR = ./MLX42/build
MLX_INCLUDE = ./MLX42/include
INCLUDES = -I./include -I$(MLX_INCLUDE)

# Operating system detection
UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Darwin)
	CMAKE_CMD = $(shell which cmake || echo /opt/homebrew/bin/cmake)
	MLX_FLAGS = -lmlx42 -lglfw -lm -L$(MLX_DIR) -L/opt/homebrew/lib
else
	CMAKE_CMD = cmake
	MLX_FLAGS = -lmlx42 -lglfw -lm -ldl -pthread -L$(MLX_DIR) -L/usr/lib -L/usr/lib/x86_64-linux-gnu
endif

# Source files
SRC_DIR = src
SRCS = main.c init_game.c game_state.c init_game_4.c init_game_5.c \
init_game_2.c game_elements.c hide_elements.c animation_update.c \
init_game_hooks.c player.c player_animation.c player_animation_utils.c \
player_cleanup.c player_disable.c player_disable2.c player_frames.c \
player_frames_utils.c player_load.c player_load_utils.c player_utils.c \
player_utils2.c map.c map_process.c map_read.c map_validate.c \
map_validate_content.c map_cleanup.c coin.c coin_utils.c coin_window.c \
coin_display.c coin_map.c coin_collection.c coin_collision_utils.c \
coin_animation.c wall.c wall_utils.c key_handler.c player_movement.c \
get_next_line.c get_next_line_utils.c collision.c text.c trap.c \
trap_collision.c trap_utils.c fire_init.c fire_update.c fire_update_utils.c \
fire_collision1.c fire_collision_utils.c exit_activation.c exit_animation.c \
exit_collision.c trap_collision_utils.c exit_collision_handler.c \
exit_collision_handler2.c exit_init.c update_game.c init_fireball.c \
fireball_position.c fireball_update.c fireball_collision.c cleanup.c \
cleanup_coins.c cleanup_fireball.c cleanup_fire_trap.c cleanup_text.c \
init_background.c background_utils.c screen.c screen_text.c \
disable_sprites_1.c disable_sprites_2.c disable_sprites_3.c \
start_screen.c debug_sprites.c utils.c file_validation.c map_path_validation.c

# Object files
OBJ_DIR = obj
OBJS = $(addprefix $(OBJ_DIR)/, $(SRCS:.c=.o))
DEPS = $(OBJS:.o=.d)

# Header files for dependencies
HEADERS = include/so_long.h

all: $(OBJ_DIR) mlx $(NAME)

$(OBJ_DIR):
	@mkdir -p $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(HEADERS)
	$(CC) $(CFLAGS) $(INCLUDES) -MMD -MP -c $< -o $@

$(NAME): $(OBJS)
	$(CC) $(OBJS) -o $(NAME) $(MLX_FLAGS)

mlx:
	@if [ ! -d "MLX42" ] || [ ! -d "$(MLX_DIR)" ] || [ ! -f "$(MLX_DIR)/libmlx42.a" ]; then \
		echo "Setting up MLX42..."; \
		rm -rf MLX42; \
		git clone https://github.com/codam-coding-college/MLX42.git; \
		$(CMAKE_CMD) -S MLX42 -B $(MLX_DIR); \
		$(CMAKE_CMD) --build $(MLX_DIR) -j4; \
	fi

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)

mlx_clean:
	rm -rf MLX42

re: fclean all

-include $(DEPS)

.PHONY: all clean fclean re mlx mlx_clean
