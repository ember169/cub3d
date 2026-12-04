#!/bin/bash
# Validation J1 (depuis la racine du repo) : bash tests/unit/run_j1.sh
# Par defaut, le vrai exit_game : src/core/exit/*.c (E1, A).
# Essai du banc sans E1 : EXIT_SRC=tests/unit/stub_exit.c bash tests/unit/run_j1.sh
EXIT_SRC=${EXIT_SRC:-$(ls src/core/exit/*.c)}
U=tests/unit
LOG=$U/j1_logs
mkdir -p "$LOG"
[ -f textures/test/no.xpm ] || bash $U/make_test_textures.sh
make -s -C libs/libft >/dev/null
cc $U/xkey.c -lX11 -o $U/xkey || exit 1
cc -Wall -Wextra -Werror -std=gnu17 -g3 \
	-I includes -I libs/mlx -I libs/libft/includes \
	$U/test_j1.c $EXIT_SRC \
	src/core/gfx/gfx_init.c src/core/gfx/pixel.c src/core/gfx/keys.c \
	src/mandatory/hooks.c src/mandatory/loop.c \
	-L libs/mlx -lmlx -L libs/libft -lft -lXext -lX11 -lm -lz \
	-o $U/test_j1 || exit 1

# $1 = nom du cas, $2 = commande qui ferme la fenetre (recoit l'id)
run_case() {
	valgrind --leak-check=full --show-leak-kinds=all --track-fds=yes \
		--log-file="$LOG/$1.vg" $U/test_j1 &
	pid=$!
	for _ in $(seq 50); do
		id=$(wmctrl -l | awk '$NF == "cub3D" {print $1; exit}')
		[ -n "$id" ] && break
		sleep 0.2
	done
	[ -z "$id" ] && { echo "$1 : fenetre introuvable"; kill $pid; return 1; }
	sleep 1
	$2 "$id"
	wait $pid
	code=$?
	echo "== $1 : code de sortie $code"
	grep -E "in use at exit|definitely|indirectly|possibly|still reachable|FILE DESCRIPTORS|ERROR SUMMARY" "$LOG/$1.vg" | sed 's/^==[0-9]*== /   /'
}
esc() { $U/xkey "$1"; }
cross() { wmctrl -i -c "$1"; }
run_case esc esc
run_case cross cross
echo "Logs complets : $LOG/"
