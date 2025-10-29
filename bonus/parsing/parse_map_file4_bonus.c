/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map_file4_bonus.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ilel-hla <ilel-hla@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 19:48:33 by ilel-hla          #+#    #+#             */
/*   Updated: 2025/10/07 19:48:39 by ilel-hla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

int	validate_configs(t_cub *cub)
{
	if (!cub->no_texture || !cub->so_texture
		|| !cub->we_texture || !cub->ea_texture)
		return (0);
	if (cub->floor_color == -1 || cub->ceiling_color == -1)
		return (0);
	return (1);
}

char	get_cfg_type(char *line)
{
	int	i;

	i = 0;
	while (line[i] == ' ' || line[i] == '\t')
		i++;
	if (ft_strncmp(line + i, "NO ", 3) == 0)
		return ('N');
	if (ft_strncmp(line + i, "SO ", 3) == 0)
		return ('S');
	if (ft_strncmp(line + i, "WE ", 3) == 0)
		return ('W');
	if (ft_strncmp(line + i, "EA ", 3) == 0)
		return ('E');
	if (ft_strncmp(line + i, "F ", 2) == 0)
		return ('F');
	if (ft_strncmp(line + i, "C ", 2) == 0)
		return ('C');
	return (0);
}

int	valid_comma_count(char *line)
{
	int	c;
	int	j;

	if (!line)
		return (0);
	j = 0;
	c = 0;
	while (line[j])
	{
		if (line[j] == ',')
			c++;
		j++;
	}
	return (c == 2);
}

int	check_config(t_cub *cub, char *line, int fd)
{
	while (*line == ' ' || *line == '\t')
		line++;
	if (ft_strncmp(line, "NO ", 3) == 0)
		return (parse_texture(cub, line + 3, "NO", fd));
	if (ft_strncmp(line, "SO ", 3) == 0)
		return (parse_texture(cub, line + 3, "SO", fd));
	if (ft_strncmp(line, "WE ", 3) == 0)
		return (parse_texture(cub, line + 3, "WE", fd));
	if (ft_strncmp(line, "EA ", 3) == 0)
		return (parse_texture(cub, line + 3, "EA", fd));
	if (ft_strncmp(line, "F ", 2) == 0)
		return (parse_color(cub, line + 2, 'F', fd));
	if (ft_strncmp(line, "C ", 2) == 0)
		return (parse_color(cub, line + 2, 'C', fd));
	return (0);
}

int	check_for_gaps(char *line)
{
	int	j;

	j = 0;
	while (line[j])
	{
		if (line[j] != ' ' && line[j] != '\t' && line[j] != '\n')
			return (1);
		j++;
	}
	return (0);
}
