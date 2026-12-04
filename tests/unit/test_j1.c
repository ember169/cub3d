/*
** Test J1 (non commite) : fenetre noire, sortie par ESC ou par la croix,
** avec le VRAI exit_game (E1, src/core/exit/). Lance par run_j1.sh.
** Les chemins de textures sont remplis car gfx_init les charge (G3) :
** exit_game doit donc aussi les liberer.
*/
#include "cub3d.h"

int	main(void)
{
	t_game		g;
	static char	*paths[4] = {"./textures/test/no.xpm",
		"./textures/test/so.xpm", "./textures/test/we.xpm",
		"./textures/test/ea.xpm"};
	int			i;

	ft_bzero(&g, sizeof(g));
	i = -1;
	while (++i < 4)
	{
		g.sc.tex_path[i] = ft_strdup(paths[i]);
		if (!g.sc.tex_path[i])
			exit_game(&g, 1, E_MALLOC);
	}
	gfx_init(&g);
	setup_hooks(&g);
	mlx_loop(g.mlx);
	return (0);
}
