#!/bin/bash
# Compile le test R3 (depuis la racine du repo) : bash tests/unit/build_r3.sh
# ASan : EXTRA=-fsanitize=address bash tests/unit/build_r3.sh
cc -Wall -Wextra -Werror -std=gnu17 -g3 ${EXTRA} \
	-I includes -I libs/mlx -I libs/libft/includes \
	tests/unit/test_r3.c tests/unit/stub_render.c \
	src/core/render/raycast.c src/core/render/column.c \
	src/mandatory/rules.c src/core/gfx/pixel.c \
	-L libs/libft -lft -lm \
	-o tests/unit/test_r3
