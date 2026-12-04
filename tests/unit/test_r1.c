/*
** Test R1 (non commite) : compare cast_ray au tableau du 7.10.
** Pas de MLX. Depuis R2, cast_ray lance le DDA, qui modifie side et
** map_x/map_y : on ne verifie plus que dir, delta et step.
** Build : bash tests/unit/build_r1.sh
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

static int	near(double a, double b)
{
	return (fabs(a - b) < 0.001 || (a > 1e29 && b > 1e29));
}

static int	check(t_game *g, int x, t_ray w)
{
	t_ray	r;
	int		ok;

	cast_ray(g, x, &r);
	ok = near(r.dir.x, w.dir.x) && near(r.dir.y, w.dir.y)
		&& near(r.delta.x, w.delta.x) && near(r.delta.y, w.delta.y)
		&& r.step_x == w.step_x && r.step_y == w.step_y;
	printf("x=%3d ray=(%.3f, %.3f) delta=(%.3g, %.3f) side=(%.3f, %.3f) "
		"step=(%d, %d) : %s\n", x, r.dir.x, r.dir.y, r.delta.x, r.delta.y,
		r.side.x, r.side.y, r.step_x, r.step_y, ok ? "OK" : "KO");
	return (!ok);
}

int	main(void)
{
	t_game	g;
	int		bad;
	int		i;

	ft_bzero(&g, sizeof(g));
	stub_scene(&g);
	bad = check(&g, 480, (t_ray){.dir = {0, -1}, .delta = {1e30, 1},
			.side = {-1, 0.5}, .step_x = 1, .step_y = -1});
	bad += check(&g, 0, (t_ray){.dir = {-0.66, -1}, .delta = {1 / 0.66, 1},
			.side = {0.5 / 0.66, 0.5}, .step_x = -1, .step_y = -1});
	bad += check(&g, 959, (t_ray){.dir = {0.66 * 958.0 / 960, -1},
			.delta = {960 / (0.66 * 958), 1},
			.side = {0.5 * 960 / (0.66 * 958), 0.5}, .step_x = 1,
			.step_y = -1});
	i = -1;
	while (++i < 4)
		free(g.sc.tex_path[i]);
	i = -1;
	while (g.map.grid[++i])
		free(g.map.grid[i]);
	free(g.map.grid);
	return (bad != 0);
}
