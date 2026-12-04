/*
** Test R4 (non commite). Build : bash tests/unit/build_r4.sh
** Frame en malloc, render_frame complet sur la map du 7.1 (stub_render).
** 1) colonne 480 : plafond 0..119, mur 120..600, sol 601..719
** 2) murs lateraux plus clairs/sombres selon hit_side, coins nets
** 3) ecrit /tmp/.../r4_<dir>.ppm pour chaque direction (inspection visuelle)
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

static unsigned int	px(t_game *g, int x, int y)
{
	return (*(unsigned int *)(g->frame.addr + y * g->frame.line_len + x * 4));
}

static void	dump(t_game *g, const char *path)
{
	FILE			*f;
	int				x;
	int				y;
	unsigned int	c;

	f = fopen(path, "wb");
	if (!f)
		return ;
	fprintf(f, "P6\n%d %d\n255\n", WIN_W, WIN_H);
	y = -1;
	while (++y < WIN_H)
	{
		x = -1;
		while (++x < WIN_W)
		{
			c = px(g, x, y);
			fputc((c >> 16) & 255, f);
			fputc((c >> 8) & 255, f);
			fputc(c & 255, f);
		}
	}
	fclose(f);
}

static int	check(const char *what, unsigned int got, unsigned int want)
{
	printf("%-28s 0x%06X attendu 0x%06X : %s\n", what, got, want,
		got == want ? "OK" : "KO");
	return (got != want);
}

static void	turn(t_player *p, double a)
{
	double	old;

	old = p->dir.x;
	p->dir.x = p->dir.x * cos(a) - p->dir.y * sin(a);
	p->dir.y = old * sin(a) + p->dir.y * cos(a);
	old = p->plane.x;
	p->plane.x = p->plane.x * cos(a) - p->plane.y * sin(a);
	p->plane.y = old * sin(a) + p->plane.y * cos(a);
}

int	main(int ac, char **av)
{
	t_game		g;
	int			bad;
	int			i;
	char		path[512];
	const char	*names[4] = {"N", "E", "S", "W"};

	ft_bzero(&g, sizeof(g));
	stub_scene(&g);
	g.frame = (t_img){.addr = malloc(WIN_W * WIN_H * 4), .bpp = 32,
		.line_len = WIN_W * 4, .w = WIN_W, .h = WIN_H};
	render_frame(&g);
	bad = check("x=480 y=0 plafond", px(&g, 480, 0), g.sc.ceil);
	bad += check("x=480 y=119 plafond", px(&g, 480, 119), g.sc.ceil);
	bad += check("x=480 y=120 mur (face N)", px(&g, 480, 120), 0x808080);
	bad += check("x=480 y=600 mur", px(&g, 480, 600), 0x808080);
	bad += check("x=480 y=601 sol", px(&g, 480, 601), g.sc.floor);
	bad += check("x=480 y=719 sol", px(&g, 480, 719), g.sc.floor);
	turn(&g.pl, M_PI / 4);
	render_frame(&g);
	bad += check("NE x=10 y=360 face N", px(&g, 10, 360), 0x808080);
	bad += check("NE x=950 y=360 face E", px(&g, 950, 360), 0xC0C0C0);
	snprintf(path, sizeof(path), "%s/r4_NE45.ppm", ac > 1 ? av[1] : "/tmp");
	dump(&g, path);
	turn(&g.pl, -M_PI / 4);
	i = -1;
	while (++i < 4)
	{
		render_frame(&g);
		snprintf(path, sizeof(path), "%s/r4_%s.ppm", ac > 1 ? av[1] : "/tmp",
			names[i]);
		dump(&g, path);
		turn(&g.pl, M_PI / 2);
	}
	printf("dir apres 4 quarts de tour : (%.3f, %.3f)\n", g.pl.dir.x,
		g.pl.dir.y);
	free(g.frame.addr);
	i = -1;
	while (++i < 4)
		free(g.sc.tex_path[i]);
	i = -1;
	while (g.map.grid[++i])
		free(g.map.grid[i]);
	free(g.map.grid);
	return (bad != 0);
}
