/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: v <v@student.42.fr>                        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/16 10:04:37 by lgervet           #+#    #+#             */
/*   Updated: 2026/12/04 09:56:07 by v                ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// atoi caper a 255 (0xFF) avec err en retour, '+' '-' pas accepeter
static int	read_component(char *s, int *i, int *val)
{
	int	nb;

	while (s[*i] == ' ')
		(*i)++;
	*val = 0;
	nb = 0;
	while (ft_isdigit(s[*i]))
	{
		*val = *val * 10 + (s[*i] - '0');
		nb++;
		(*i)++;
		if (*val > 255)
			return (1);
	}
	if (nb == 0)
		return (1);
	while (s[*i] == ' ')
		(*i)++;
	return (0);
}

//*out = 0x00RRGGBB)
int	parse_rgb(char *s, int *out)
{
	int	i;
	int	k;
	int	val;
	int	rgb;

	i = 0;
	k = 0;
	rgb = 0;
	while (k < 3)
	{
		if (read_component(s, &i, &val))
			return (1);
		rgb = (rgb << 8) | val;
		if (k < 2 && s[i] != ',')
			return (1);
		if (k < 2)
			i++;
		k++;
	}
	if (s[i] != '\0')
		return (1);
	*out = rgb;
	return (0);
}
