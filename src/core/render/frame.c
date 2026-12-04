/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   frame.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lgervet <42@leogervet.com>                 +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/25 16:31:24 by achavier          #+#    #+#             */
/*   Updated: 2026/12/04 15:10:39 by lgervet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/* Dessine dans g->frame sans l'afficher psk game_loop fait le put_image */
void	render_frame(t_game *g)
{
	t_ray	r;
	int		x;

	x = 0;
	while (x < WIN_W)
	{
		cast_ray(g, x, &r);
		draw_column(g, &r, x);
		if (g->zbuf)
			g->zbuf[x] = r.perp;
		x++;
	}
}
