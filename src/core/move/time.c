/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: v <v@student.42.fr>                        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/26 14:56:31 by lgervet           #+#    #+#             */
/*   Updated: 2026/12/04 09:33:36 by v                ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// sec depuis epoch, / x.0 (eviter div d'entier)
double	now_seconds(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec + tv.tv_usec / 1000000.0);
}
