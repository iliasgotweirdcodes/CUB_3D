/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youmoumn <youmoumn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 19:48:45 by ilel-hla          #+#    #+#             */
/*   Updated: 2025/10/29 17:56:27 by youmoumn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

int	init_cub(t_cub *cub)
{
	cub->map = NULL;
	cub->map_width = 0;
	cub->map_height = 0;
	cub->no_texture = NULL;
	cub->so_texture = NULL;
	cub->we_texture = NULL;
	cub->ea_texture = NULL;
	cub->door_texture = "./textures/door.xpm";
	cub->floor_color = -1;
	cub->ceiling_color = -1;
	cub->key = NULL;
	cub->mouse_x = 0;
	cub->mouse_y = 0;
	return (1);
}

int	parse_cfg(t_cub *cub, int fd)
{
	int		count;
	int		found_line;
	char	*line;

	count = 0;
	found_line = 0;
	line = get_next_line(fd);
	while (line)
	{
		found_line = 1;
		handle_cfg_line(cub, line, &count, fd);
		line = get_next_line(fd);
	}
	if (!found_line)
		ft_error(cub, NULL, "Map is empty\n", fd);
	if (count != 6 || !validate_configs(cub))
		ft_error(cub, NULL, "Config missing or invalid\n", fd);
	return (close(fd), 1);
}

void	check_texture_file(const char *path, t_cub *cub)
{
	int	fd;

	if (access(path, F_OK) != 0)
		ft_error(cub, NULL, "Texture file does not exist\n", -1);
	if (access(path, R_OK) != 0)
		ft_error(cub, NULL, "No read permission for texture file\n", -1);
	fd = open(path, O_RDONLY);
	if (fd < 0)
		ft_error(cub, NULL, "Cannot open texture file\n", -1);
	close(fd);
}

void	check_all_textures(t_cub *cub)
{
	check_texture_file(cub->no_texture, cub);
	check_texture_file(cub->so_texture, cub);
	check_texture_file(cub->we_texture, cub);
	check_texture_file(cub->ea_texture, cub);
	check_texture_file(cub->door_texture, cub);
}

int	parsing(char *file, t_cub *cub)
{
	int	fd;

	fd = open(file, O_RDONLY);
	if (fd < 0)
		return (ft_putstr_fd("Error\ncannot open file\n", 2), 0);
	if (!check_file_extension(file))
		return (close(fd), 0);
	init_cub(cub);
	parse_cfg(cub, fd);
	check_all_textures(cub);
	close(fd);
	if (!read_map(file, cub))
		return (free_textures(cub), ft_putstr_fd("Error\ninvalid map!\n", 2), 0);
	parse_map(cub);
	return (1);
}
