/*
** Test G1 (non commite) : degrade rouge, ESC / croix pour quitter.
** exit_game et destroy_gfx sont des stubs en attendant E1 (A).
** Build : voir tests/unit/build_g1.sh
*/
#include "cub3d.h"
#include <stdio.h>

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
	destroy_gfx(g);
	exit(status);
}

static int	on_key(int keysym, t_game *g)
{
	if (keysym == XK_Escape)
		exit_game(g, 0, NULL);
	return (0);
}

static int	on_cross(t_game *g)
{
	exit_game(g, 0, NULL);
	return (0);
}

int	main(void)
{
	t_game	g;
	int		x;
	int		y;

	ft_bzero(&g, sizeof(g));
	gfx_init(&g);
	y = -1;
	while (++y < WIN_H)
	{
		x = -1;
		while (++x < WIN_W)
			put_pixel(&g.frame, x, y, (x * 255 / WIN_W) << 16);
	}
	put_pixel(&g.frame, -1, 0, 0xFFFFFF);
	put_pixel(&g.frame, WIN_W, WIN_H, 0xFFFFFF);
	mlx_put_image_to_window(g.mlx, g.win, g.frame.ptr, 0, 0);
	mlx_hook(g.win, KeyPress, KeyPressMask, on_key, &g);
	mlx_hook(g.win, DestroyNotify, 0, on_cross, &g);
	mlx_loop(g.mlx);
	return (0);
}
