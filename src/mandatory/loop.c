/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   loop.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: v <v@student.42.fr>                        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/14 10:35:18 by achavier          #+#    #+#             */
/*   Updated: 2026/12/04 09:33:32 by v                ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// le dt est call chaque frame donc "s'adapte" au frame rate
// caper a MAX_DT pour eviter le tunneling 
int	game_loop(t_game *g)
{
	double	t;
	double	dt;

	t = now_seconds();
	dt = t - g->last_time;
	g->last_time = t;
	if (dt > MAX_DT)
		dt = MAX_DT;
	update_player(g, dt);
	render_frame(g);
	mlx_put_image_to_window(g->mlx, g->win, g->frame.ptr, 0, 0);
	return (0);
}
