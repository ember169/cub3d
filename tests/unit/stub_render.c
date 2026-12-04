/*
** Stub de scene (non commite, roadmap 9.1) : remplace le parsing de A
** pour developper R1-R5. Map du 7.1, couleurs de gen_maps.sh, joueur N
** en (2.5, 2.5). Textures : textures/test/{no,so,we,ea}.xpm (bash tests/gen_maps.sh).
** A appeler apres ft_bzero(g) et avant gfx_init.
*/
#include "cub3d.h"

void	stub_scene(t_game *g);

static void	stub_textures(t_game *g)
{
	static char	*paths[4] = {"./textures/test/no.xpm",
		"./textures/test/so.xpm", "./textures/test/we.xpm",
		"./textures/test/ea.xpm"};
	int			i;

	i = 0;
	while (i < 4)
	{
		g->sc.tex_path[i] = ft_strdup(paths[i]);
		if (!g->sc.tex_path[i])
			exit_game(g, 1, E_MALLOC);
		i++;
	}
}

/* Comme P8 : N en (2, 2), pos au centre de la case, puis N devient 0 */
static void	stub_player(t_game *g)
{
	g->pl.pos = (t_vec){2.5, 2.5};
	g->pl.dir = (t_vec){0, -1};
	g->pl.plane = (t_vec){-g->pl.dir.y * FOV_PLANE, g->pl.dir.x * FOV_PLANE};
	g->map.grid[2][2] = '0';
}

void	stub_scene(t_game *g)
{
	g->map.grid = ft_split("11111\n10001\n10N01\n10001\n11111", '\n');
	if (!g->map.grid)
		exit_game(g, 1, E_MALLOC);
	g->map.w = 5;
	g->map.h = 5;
	g->sc.floor = (220 << 16) | (100 << 8) | 0;
	g->sc.ceil = (225 << 16) | (30 << 8) | 0;
	g->sc.found = ALL_ELEMS;
	stub_textures(g);
	stub_player(g);
}
