#!/bin/bash
# Compile le test R5 (depuis la racine du repo) : bash tests/unit/build_r5.sh
cc -Wall -Wextra -Werror -std=gnu17 -g3 ${EXTRA} \
	-I includes -I libs/mlx -I libs/libft/includes \
	tests/unit/test_r5.c tests/unit/stub_render.c \
	src/core/render/raycast.c src/core/render/column.c \
	src/core/render/frame.c \
	src/mandatory/rules.c src/core/gfx/pixel.c \
	-L libs/mlx -lmlx -L libs/libft -lft -lXext -lX11 -lm -lz \
	-o tests/unit/test_r5
