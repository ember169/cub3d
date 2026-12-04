/*
** Test R5 (non commite). Build : bash tests/unit/build_r5.sh
** Textures de test chargees par la MLX (sans fenetre), frame en malloc.
** Spawn N puis 3 quarts de tour : r5_<dir>.ppm, la barre claire doit etre
** a GAUCHE sur chaque face. Puis colle au mur (texture qui ne glisse pas).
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

static void	dump(t_game *g, const char *dir, const char *name)
{
	FILE			*f;
	char			path[512];
	int				i;
	unsigned int	c;

	snprintf(path, sizeof(path), "%s/r5_%s.ppm", dir, name);
	f = fopen(path, "wb");
	if (!f)
		return ;
	fprintf(f, "P6\n%d %d\n255\n", WIN_W, WIN_H);
	i = -1;
	while (++i < WIN_W * WIN_H)
	{
		c = *(unsigned int *)(g->frame.addr + (i / WIN_W) * g->frame.line_len
				+ (i % WIN_W) * 4);
		fputc((c >> 16) & 255, f);
		fputc((c >> 8) & 255, f);
		fputc(c & 255, f);
	}
	fclose(f);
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

static void	load(t_game *g)
{
	int		i;
	t_img	*t;

	g->mlx = mlx_init();
	i = -1;
	while (++i < 4)
	{
		t = &g->tex[i];
		t->ptr = mlx_xpm_file_to_image(g->mlx, g->sc.tex_path[i], &t->w, &t->h);
		if (!t->ptr)
			exit_game(g, 1, E_TEXLOAD);
		t->addr = mlx_get_data_addr(t->ptr, &t->bpp, &t->line_len, &t->endian);
	}
}

int	main(int ac, char **av)
{
	t_game		g;
	int			i;
	const char	*dir;
	const char	*names[4] = {"N", "E", "S", "W"};

	dir = "/tmp";
	if (ac > 1)
		dir = av[1];
	ft_bzero(&g, sizeof(g));
	stub_scene(&g);
	load(&g);
	g.frame = (t_img){.addr = malloc(WIN_W * WIN_H * 4), .bpp = 32,
		.line_len = WIN_W * 4, .w = WIN_W, .h = WIN_H};
	i = -1;
	while (++i < 4)
	{
		render_frame(&g);
		dump(&g, dir, names[i]);
		turn(&g.pl, M_PI / 2);
	}
	g.pl.pos = (t_vec){2.5, 1.05};
	render_frame(&g);
	dump(&g, dir, "close");
	free(g.frame.addr);
	i = -1;
	while (++i < 4)
		mlx_destroy_image(g.mlx, g.tex[i].ptr);
	mlx_destroy_display(g.mlx);
	free(g.mlx);
	i = -1;
	while (++i < 4)
		free(g.sc.tex_path[i]);
	i = -1;
	while (g.map.grid[++i])
		free(g.map.grid[i]);
	free(g.map.grid);
	return (0);
}
