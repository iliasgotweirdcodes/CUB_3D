/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   red_map.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youmoumn <youmoumn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 23:41:22 by youmoumn          #+#    #+#             */
/*   Updated: 2025/08/29 23:41:23 by youmoumn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */



#include "cub.h"

int	get_heigth(char *line)
{
	int	len;
	int	fd;

	fd = open(line, O_RDONLY);
	if (fd == -1)
		return (0);
	line = get_next_line(fd);
	len = 0;
	while (line)
	{
		len++;
		free(line);
		line = get_next_line(fd);
	}
	close (fd);
	return (len);
}

char **red_map(char *file)
{
    int		fd;
	int		height;
	char	*line;
	char	**map;
	int		i;

	height = get_heigth(file);
	fd = open(file, O_RDONLY);
	if (fd == -1)
		return (NULL);
	map = malloc((height + 1) * sizeof(char *));
	if (!map)
		return (close(fd), NULL);
	i = 0;
	line = get_next_line(fd);
	while (line)
	{
		map[i] = line;
		line = get_next_line(fd);
		i++;
	}
	map[i] = NULL;
	close (fd);
	return (map);
}