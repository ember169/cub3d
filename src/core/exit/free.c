/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: v <v@student.42.fr>                        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/14 17:02:15 by lgervet           #+#    #+#             */
/*   Updated: 2026/12/04 10:53:16 by v                ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

//utile pendant la contruction de la map par exemple
void	free_tab(char **tab)
{
	int	i;

	if (!tab)
		return ;
	i = 0;
	while (tab[i])
	{
		free(tab[i]);
		i++;
	}
	free(tab);
}

void	free_scene(t_scene *sc)
{
	int	i;

	i = 0;
	while (i < 4)
	{
		free(sc->tex_path[i]);
		sc->tex_path[i] = NULL;
		i++;
	}
	free_tab(sc->lines);
	sc->lines = NULL;
}
