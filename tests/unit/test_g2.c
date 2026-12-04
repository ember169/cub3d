/*
** Test G2 (non commite) : affiche l'etat des touches a chaque changement.
** exit_game et destroy_gfx sont des stubs en attendant E1 (A).
** Build : bash tests/unit/build_g2.sh
*/
#include "cub3d.h"
#include <stdio.h>
#include <string.h>

void	destroy_gfx(t_game *g)
{
	if (g->frame.ptr)
		mlx_destroy_image(g->mlx, g->frame.ptr);
	if (g->win)
		mlx_destroy_window(g->mlx, g->win);
	if (g->mlx)
	{
		mlx_destroy_display(g->mlx);
		free(g->mlx);
	}
}

void	exit_game(t_game *g, int status, char *msg)
{
	if (msg)
		fprintf(stderr, "Error\n%s\n", msg);
	printf("exit_game(status=%d)\n", status);
	destroy_gfx(g);
	exit(status);
}

static int	test_loop(t_game *g)
{
	static int	prev[K_COUNT];

	if (memcmp(prev, g->keys, sizeof(prev)))
	{
		printf("W=%d A=%d S=%d D=%d L=%d R=%d\n", g->keys[K_W], g->keys[K_A],
			g->keys[K_S], g->keys[K_D], g->keys[K_LEFT], g->keys[K_RIGHT]);
		fflush(stdout);
		memcpy(prev, g->keys, sizeof(prev));
	}
	return (game_loop(g));
}

int	main(void)
{
	t_game	g;

	ft_bzero(&g, sizeof(g));
	gfx_init(&g);
	setup_hooks(&g);
	mlx_loop_hook(g.mlx, test_loop, &g);
	mlx_loop(g.mlx);
	return (0);
}
