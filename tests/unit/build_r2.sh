#!/bin/bash
# Compile le test R2 (depuis la racine du repo) : bash tests/unit/build_r2.sh
# ASan : EXTRA=-fsanitize=address bash tests/unit/build_r2.sh
cc -Wall -Wextra -Werror -std=gnu17 -g3 ${EXTRA} \
	-I includes -I libs/mlx -I libs/libft/includes \
	tests/unit/test_r2.c tests/unit/stub_render.c \
	src/core/render/raycast.c src/mandatory/rules.c \
	-Wl,--wrap=is_solid -L libs/libft -lft -lm \
	-o tests/unit/test_r2
