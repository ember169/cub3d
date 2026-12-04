/*
** Test R3 (non commite). Build : bash tests/unit/build_r3.sh
** Pas de MLX : la frame est un simple malloc, dessinee par le vrai put_pixel.
** 1) colonnes 0 et 480 : perp = 1.5, mur dessine de y = 120 a y = 600 (7.10)
** 2) les 960 colonnes face au mur Nord : perp = 1.5 partout (pas de fisheye)
** 3) colle au mur (0.001, puis 0) : perp >= MIN_PERP, colonne 0..719
*/
#include "cub3d.h"
#include <stdio.h>

void	stub_scene(t_game *g);

void	exit_game(t_game *g, int status, char *msg)
{
	(void)g;
	if (msg)
		fprintf(stderr, "Error\n%s\n", msg);
	exit(status);
}

/* Premiere et derniere ligne peintes en blanc dans la colonne x */
static void	painted(t_game *g, int x, int *top, int *bot)
{
	int	y;

	*top = -1;
	*bot = -1;
	y = -1;
	while (++y < WIN_H)
	{
		if (*(unsigned int *)(g->frame.addr + y * g->frame.line_len + x * 4))
		{
			if (*top < 0)
				*top = y;
			*bot = y;
		}
	}
}

static int	check_col(t_game *g, int x, double want_perp, int want_top,
		int want_bot)
{
	t_ray	r;
	int		top;
	int		bot;
	int		ok;

	cast_ray(g, x, &r);
	ft_bzero(g->frame.addr, g->frame.line_len * g->frame.h);
	draw_column(g, &r, x);
	painted(g, x, &top, &bot);
	ok = fabs(r.perp - want_perp) < 1e-9 && top == want_top
		&& bot == want_bot;
	printf("pos=(%.3f, %.3f) x=%3d perp=%.4g mur y=%d..%d (line_h=%d) : %s\n",
		g->pl.pos.x, g->pl.pos.y, x, r.perp, top, bot, bot - top,
		ok ? "OK" : "KO");
	return (!ok);
}

static int	flat_wall(t_game *g)
{
	t_ray	r;
	int		x;
	int		bad;

	bad = 0;
	x = -1;
	while (++x < WIN_W)
	{
		cast_ray(g, x, &r);
		if (fabs(r.perp - 1.5) > 1e-9)
			bad++;
	}
	printf("960 colonnes face au mur : perp = 1.5 partout : %s\n",
		bad ? "KO" : "OK");
	return (bad != 0);
}

static void	free_all(t_game *g)
{
	int	i;

	i = -1;
	while (++i < 4)
		free(g->sc.tex_path[i]);
	i = -1;
	while (g->map.grid[++i])
		free(g->map.grid[i]);
	free(g->map.grid);
}

int	main(void)
{
	t_game	g;
	int		bad;

	ft_bzero(&g, sizeof(g));
	stub_scene(&g);
	g.frame = (t_img){.addr = malloc(WIN_W * WIN_H * 4), .bpp = 32,
		.line_len = WIN_W * 4, .w = WIN_W, .h = WIN_H};
	if (!g.frame.addr)
		return (1);
	bad = check_col(&g, 0, 1.5, 120, 600);
	bad += check_col(&g, 480, 1.5, 120, 600);
	bad += flat_wall(&g);
	g.pl.pos = (t_vec){2.5, 1.001};
	bad += check_col(&g, 480, 0.001, 0, WIN_H - 1);
	g.pl.pos = (t_vec){2.5, 1.0};
	bad += check_col(&g, 480, MIN_PERP, 0, WIN_H - 1);
	free(g.frame.addr);
	free_all(&g);
	return (bad != 0);
}
