#!/bin/bash
# Compile le test R1 (depuis la racine du repo) : bash tests/unit/build_r1.sh
cc -Wall -Wextra -Werror -std=gnu17 -g3 ${EXTRA} \
	-I includes -I libs/mlx -I libs/libft/includes \
	tests/unit/test_r1.c tests/unit/stub_render.c src/core/render/raycast.c src/mandatory/rules.c \
	-L libs/libft -lft -lm \
	-o tests/unit/test_r1
