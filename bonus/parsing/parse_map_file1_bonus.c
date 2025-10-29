/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map_file1_bonus.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ilel-hla <ilel-hla@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 19:47:57 by ilel-hla          #+#    #+#             */
/*   Updated: 2025/10/07 19:48:01 by ilel-hla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

int	map_height_loop(int fd, int *started)
{
	int		count;
	char	*line;

	count = 0;
	while (1)
	{
		line = get_next_line(fd);
		if (!line)
			break ;
		if (!*started && !is_map_line(line))
		{
			free(line);
			continue ;
		}
		*started = 1;
		if (*started && !check_for_gaps(line))
		{
			free(line);
			break ;
		}
		count++;
		free(line);
	}
	return (count);
}

int	map_height(char *file)
{
	int		fd;
	int		count;
	int		started;

	started = 0;
	fd = open(file, O_RDONLY);
	if (fd < 0)
		return (0);
	count = map_height_loop(fd, &started);
	close(fd);
	return (count);
}

int	handle_map_width_line(char *line, int *started, int *max_width)
{
	int	len;

	if (!*started && !is_map_line(line))
	{
		free(line);
		return (0);
	}
	*started = 1;
	if (*started && !check_for_gaps(line))
	{
		free(line);
		return (1);
	}
	len = 0;
	while (line[len] && line[len] != '\n')
		len++;
	if (len > *max_width)
		*max_width = len;
	free(line);
	return (0);
}

int	map_width_loop(int fd, int *started)
{
	int		max_width;
	char	*line;
	int		stop;

	max_width = 0;
	stop = 0;
	line = get_next_line(fd);
	while (line && !stop)
	{
		stop = handle_map_width_line(line, started, &max_width);
		if (!stop)
			line = get_next_line(fd);
	}
	return (max_width);
}

int	map_width(char *file)
{
	int		fd;
	int		max_width;
	int		started;

	started = 0;
	fd = open(file, O_RDONLY);
	if (fd < 0)
		return (0);
	max_width = map_width_loop(fd, &started);
	close(fd);
	return (max_width);
}
