/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map_file_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ilel-hla <ilel-hla@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 19:47:33 by ilel-hla          #+#    #+#             */
/*   Updated: 2025/10/08 17:14:53 by ilel-hla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

char	**get_texture_dst(t_cub *cub, char *id, char *trim, int fd)
{
	if (ft_strlen(id) == 2 && ft_strncmp(id, "NO", 2) == 0)
		return (&cub->no_texture);
	if (ft_strlen(id) == 2 && ft_strncmp(id, "SO", 2) == 0)
		return (&cub->so_texture);
	if (ft_strlen(id) == 2 && ft_strncmp(id, "WE", 2) == 0)
		return (&cub->we_texture);
	if (ft_strlen(id) == 2 && ft_strncmp(id, "EA", 2) == 0)
		return (&cub->ea_texture);
	free(trim);
	ft_error(cub, NULL, "Invalid texture identifier\n", fd);
	return (NULL);
}

int	parse_texture(t_cub *cub, char *line, char *id, int fd)
{
	char	*trim;
	char	**dst;

	while (*line == ' ' || *line == '\t')
		line++;
	trim = ft_strtrim(line, " \t\n");
	if (!trim)
		ft_error(cub, NULL, "Failed to allocate memory for texture\n", fd);
	dst = get_texture_dst(cub, id, trim, fd);
	if (*dst != NULL)
	{
		free(trim);
		ft_error(cub, NULL, "Duplicate texture config\n", fd);
	}
	*dst = trim;
	return (1);
}

void	validate_rgb(char **split, int *rgb, t_cub *cub, int fd)
{
	int		i;
	char	*trim;

	i = 0;
	while (i < 3)
	{
		trim = ft_strtrim(split[i], " \t\n\r");
		rgb[i] = ft_atoi(trim);
		free(trim);
		if (rgb[i] < 0 || rgb[i] > 255)
		{
			free_split(split);
			ft_error(cub, NULL, "Color values must be between 0 and 255\n", fd);
		}
		i++;
	}
}

int	parse_color(t_cub *cub, char *line, char id, int fd)
{
	char	**split;
	int		rgb[3];
	int		color;

	while (*line == ' ' || *line == '\t')
		line++;
	split = ft_split(line, ',');
	if (!valid_comma_count(line) || !split || !split[0] || !split[1]
		|| !split[2] || split[3])
	{
		free_split(split);
		ft_error(cub, NULL, "Color needs three values, split by two ','\n", fd);
	}
	validate_rgb(split, rgb, cub, fd);
	free_split(split);
	color = (rgb[0] << 16) | (rgb[1] << 8) | rgb[2];
	if (id == 'F')
		cub->floor_color = color;
	else if (id == 'C')
		cub->ceiling_color = color;
	return (1);
}

void	handle_cfg_line(t_cub *cub, char *line, int *count, int fd)
{
	char	*tmp;

	tmp = line;
	while (*tmp == ' ' || *tmp == '\t')
		tmp++;
	if (*tmp == '\n' || *tmp == '\0')
		free(line);
	else if (*count < 6)
	{
		if (check_config(cub, line, fd))
			(*count)++;
		else
		{
			free(line);
			ft_error(cub, NULL, "Invalid config line\n", fd);
		}
		free(line);
	}
	else if (get_cfg_type(tmp))
		ft_error(cub, line, "Too many configuration lines\n", fd);
	else if (!is_map_line(tmp))
		ft_error(cub, line, "Invalid Config or bad character\n", fd);
	else
		free(line);
}
