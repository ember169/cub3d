/*
** Test R2 (non commite). Build : bash tests/unit/build_r2.sh
** -Wl,--wrap=is_solid : chaque appel de run_dda a is_solid passe par
** __wrap_is_solid, qui note la case puis appelle le vrai is_solid (rules.c).
** 1) colonnes 0 et 480 : cases visitees et hit_side du 7.10
** 2) 360 degres x 960 colonnes, a 5 positions dont collee au mur (ASan)
** 3) case ' ' dans la map : le rayon s'y arrete
*/
#include "cub3d.h"
#include <stdio.h>
#include <string.h>

void		stub_scene(t_game *g);
int			__real_is_solid(t_game *g, int x, int y);

static char	g_log[256];
static int	g_logging;

int	__wrap_is_solid(t_game *g, int x, int y)
{
	char	cell[16];

	if (g_logging && strlen(g_log) < sizeof(g_log) - 16)
	{
		snprintf(cell, sizeof(cell), "(%d,%d) ", x, y);
		strcat(g_log, cell);
	}
	return (__real_is_solid(g, x, y));
}

void	exit_game(t_game *g, int status, char *msg)
{
	(void)g;
	if (msg)
		fprintf(stderr, "Error\n%s\n", msg);
	exit(status);
}

static int	check_col(t_game *g, int x, char *want, int want_side)
{
	t_ray	r;
	int		ok;

	g_log[0] = '\0';
	g_logging = 1;
	cast_ray(g, x, &r);
	g_logging = 0;
	ok = !strcmp(g_log, want) && r.hit_side == want_side;
	printf("x=%3d visite %shit_side=%d : %s\n", x, g_log, r.hit_side,
		ok ? "OK" : "KO");
	if (!ok)
		printf("      attendu %shit_side=%d\n", want, want_side);
	return (!ok);
}

/* Toute la frame, tous les degres : sous ASan, aucun acces hors grille */
static int	sweep(t_game *g, double px, double py)
{
	t_ray	r;
	int		deg;
	int		x;
	int		bad;

	g->pl.pos = (t_vec){px, py};
	bad = 0;
	deg = -1;
	while (++deg < 360)
	{
		g->pl.dir = (t_vec){sin(deg * M_PI / 180), -cos(deg * M_PI / 180)};
		g->pl.plane = (t_vec){-g->pl.dir.y * FOV_PLANE,
			g->pl.dir.x * FOV_PLANE};
		x = -1;
		while (++x < WIN_W)
		{
			cast_ray(g, x, &r);
			if (g->map.grid[r.map_y][r.map_x] != '1')
				bad++;
		}
	}
	printf("balayage 360 deg depuis (%.3f, %.3f) : %s\n", px, py,
		bad ? "KO" : "OK");
	return (bad != 0);
}

static int	check_space(t_game *g)
{
	t_ray	r;

	g->map.grid[1][2] = ' ';
	g->pl.pos = (t_vec){2.5, 2.5};
	g->pl.dir = (t_vec){0, -1};
	g->pl.plane = (t_vec){FOV_PLANE, 0};
	cast_ray(g, 480, &r);
	g->map.grid[1][2] = '0';
	printf("case ' ' en (2,1) : arret en (%d,%d) : %s\n", r.map_x, r.map_y,
		(r.map_x == 2 && r.map_y == 1) ? "OK" : "KO");
	return (!(r.map_x == 2 && r.map_y == 1));
}

int	main(void)
{
	t_game	g;
	int		bad;
	int		i;

	ft_bzero(&g, sizeof(g));
	stub_scene(&g);
	bad = check_col(&g, 0, "(2,2) (2,1) (1,1) (1,0) ", 1);
	bad += check_col(&g, 480, "(2,2) (2,1) (2,0) ", 1);
	bad += sweep(&g, 2.5, 2.5);
	bad += sweep(&g, 1.001, 1.001);
	bad += sweep(&g, 3.999, 3.999);
	bad += sweep(&g, 1.001, 3.999);
	bad += sweep(&g, 3.999, 1.5);
	bad += check_space(&g);
	i = -1;
	while (++i < 4)
		free(g.sc.tex_path[i]);
	i = -1;
	while (g.map.grid[++i])
		free(g.map.grid[i]);
	free(g.map.grid);
	return (bad != 0);
}
