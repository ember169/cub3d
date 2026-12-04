/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gfx_init.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lgervet <42@leogervet.com>                 +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/13 11:08:54 by achavier          #+#    #+#             */
/*   Updated: 2026/12/04 14:40:12 by lgervet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	load_texture(t_game *g, int i)
{
	t_img	*t;

	t = &g->tex[i];
	t->ptr = mlx_xpm_file_to_image(g->mlx, g->sc.tex_path[i], &t->w, &t->h);
	if (!t->ptr)
		exit_game(g, 1, E_TEXLOAD);
	t->addr = mlx_get_data_addr(t->ptr, &t->bpp, &t->line_len, &t->endian);
}

void	gfx_init(t_game *g)
{
	int	i;

	g->mlx = mlx_init();
	if (!g->mlx)
		exit_game(g, 1, E_MLX);
	i = 0;
	while (i < 4)
		load_texture(g, i++);
	g->win = mlx_new_window(g->mlx, WIN_W, WIN_H, WIN_TITLE);
	if (!g->win)
		exit_game(g, 1, E_MLX);
	g->frame.ptr = mlx_new_image(g->mlx, WIN_W, WIN_H);
	if (!g->frame.ptr)
		exit_game(g, 1, E_MLX);
	g->frame.addr = mlx_get_data_addr(g->frame.ptr, &g->frame.bpp,
			&g->frame.line_len, &g->frame.endian);
	g->frame.w = WIN_W;
	g->frame.h = WIN_H;
}
