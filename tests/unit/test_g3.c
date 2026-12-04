/*
** Test G3 (non commite). exit_game/destroy_gfx : stubs suivant E1 (A).
** Build : bash tests/unit/build_g3.sh
** ./tests/unit/test_g3          verifie les texels, puis fenetre (ESC)
** ./tests/unit/test_g3 auto     verifie les texels et quitte (valgrind)
** ./tests/unit/test_g3 corrupt  WE = corrupt.xpm : attendu Error + 0 fuite
*/
#include "cub3d.h"
#include <stdio.h>
#include <string.h>

void		stub_scene(t_game *g);

static const int	g_bg[4] = {0x1D3557, 0x6A040F, 0x2D6A4F, 0x5A189A};
static const int	g_fg[4] = {0xF1FAEE, 0xFFBA08, 0xD8F3DC, 0xE0AAFF};

void	destroy_gfx(t_game *g)
{
	int	i;

	i = -1;
	while (++i < 4)
		if (g->tex[i].ptr)
			mlx_destroy_image(g->mlx, g->tex[i].ptr);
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
	int	i;

	if (msg)
		fprintf(stderr, "Error\n%s\n", msg);
	i = -1;
	while (++i < 4)
		free(g->sc.tex_path[i]);
	if (g->map.grid)
	{
		i = -1;
		while (g->map.grid[++i])
			free(g->map.grid[i]);
		free(g->map.grid);
	}
	destroy_gfx(g);
	exit(status);
}

/* Motif du 12 : barre a gauche (x < 8) + bloc en haut a gauche */
static int	check_tex(t_img *t, int i)
{
	int	x;
	int	y;
	int	want;
	int	bad;

	bad = 0;
	y = -1;
	while (++y < t->h)
	{
		x = -1;
		while (++x < t->w)
		{
			want = g_bg[i];
			if (x < 8 || (y < 8 && x < 32))
				want = g_fg[i];
			if ((get_texel(t, x, y) & 0xFFFFFF) != want)
				bad++;
		}
	}
	if (get_texel(t, t->w, 0) != get_texel(t, t->w - 1, 0)
		|| get_texel(t, -1, t->h) != get_texel(t, 0, t->h - 1))
		bad++;
	printf("tex[%d] %dx%d : %s\n", i, t->w, t->h, bad ? "KO" : "OK");
	return (bad);
}

/* Copie chaque texture dans un coin de la frame, via get_texel/put_pixel */
static void	blit_all(t_game *g)
{
	int	i;
	int	x;
	int	y;
	int	ox;
	int	oy;

	i = -1;
	while (++i < 4)
	{
		ox = (i % 2) * (WIN_W - g->tex[i].w);
		oy = (i / 2) * (WIN_H - g->tex[i].h);
		y = -1;
		while (++y < g->tex[i].h)
		{
			x = -1;
			while (++x < g->tex[i].w)
				put_pixel(&g->frame, ox + x, oy + y,
					get_texel(&g->tex[i], x, y));
		}
	}
}

int	main(int ac, char **av)
{
	t_game	g;
	int		bad;
	int		i;

	memset(&g, 0, sizeof(g));
	stub_scene(&g);
	if (ac > 1 && !strcmp(av[1], "corrupt"))
	{
		free(g.sc.tex_path[EL_WE]);
		g.sc.tex_path[EL_WE] = ft_strdup("./textures/test/corrupt.xpm");
	}
	gfx_init(&g);
	bad = 0;
	i = -1;
	while (++i < 4)
		bad += check_tex(&g.tex[i], i);
	if (ac > 1 && !strcmp(av[1], "auto"))
		exit_game(&g, bad != 0, NULL);
	blit_all(&g);
	setup_hooks(&g);
	mlx_loop(g.mlx);
	return (0);
}
