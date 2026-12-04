#!/bin/bash
# Compile le test G3 (depuis la racine du repo) : bash tests/unit/build_g3.sh
cc -Wall -Wextra -Werror -std=gnu17 -g3 \
	-I includes -I libs/mlx -I libs/libft/includes \
	tests/unit/test_g3.c tests/unit/stub_render.c \
	src/core/gfx/gfx_init.c src/core/gfx/pixel.c \
	src/core/gfx/keys.c src/mandatory/hooks.c src/mandatory/loop.c \
	-L libs/mlx -lmlx -L libs/libft -lft -lXext -lX11 -lm -lz \
	-o tests/unit/test_g3
