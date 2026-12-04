/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_line.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: v <v@student.42.fr>                        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/15 17:08:23 by lgervet           #+#    #+#             */
/*   Updated: 2026/12/04 10:39:20 by v                ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	is_blank(char *line)
{
	while (*line == ' ')
		line++;
	return (*line == '\0');
}

//agrandit le tableau a chaque call
static int	tab_push(char ***tab, char *line)
{
	char	**new;
	int		n;

	n = 0;
	while (*tab && (*tab)[n])
		n++;
	new = malloc((n + 2) * sizeof(char *));
	if (!new)
		return (1);
	ft_memcpy(new, *tab, n * sizeof(char *));
	new[n] = line;
	new[n + 1] = NULL;
	free(*tab);
	*tab = new;
	return (0);
}

// si err alloc gnl continue pour vides sa static
static void	push_all_lines(int fd, char ***tab, int *err)
{
	char	*line;
	size_t	len;

	line = get_next_line(fd);
	while (line)
	{
		len = ft_strlen(line);
		if (len && line[len - 1] == '\n')
			line[len - 1] = '\0';
		if (*err || tab_push(tab, line))
		{
			*err = 1;
			free(line);
		}
		line = get_next_line(fd);
	}
}

/*
	lit TOUT le fichier dans g->sc.lines
	(tableau de chaînes, sans '\n', lignes vides conservées)
	(parce que gnagnagna pas de split vu que on veut des lignes vide mais pas trop)
*/
char	**read_lines(char *path, int *err)
{
	char	**tab;
	int		fd;

	tab = NULL;
	fd = open(path, O_RDONLY);
	if (fd < 0)
	{
		*err = 1;
		return (NULL);
	}
	push_all_lines(fd, &tab, err);
	close(fd);
	if (*err)
	{
		free_tab(tab);
		return (NULL);
	}
	return (tab);
}
