/*
** exit_game provisoire (non commite), selon le pseudo-code E1 de la roadmap.
** Sert uniquement a verifier le banc run_j1.sh avant l'arrivee de E1 (A).
*/
#include "cub3d.h"

void	free_tab(char **tab)
{
	int	i;

	if (!tab)
		return ;
	i = 0;
	while (tab[i])
		free(tab[i++]);
	free(tab);
}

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
	{
		write(2, "Error\n", 6);
		write(2, msg, ft_strlen(msg));
		write(2, "\n", 1);
	}
	i = -1;
	while (++i < 4)
		free(g->sc.tex_path[i]);
	free_tab(g->sc.lines);
	free_tab(g->map.grid);
	destroy_gfx(g);
	exit(status);
}
