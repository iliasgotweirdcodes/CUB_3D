/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   door_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ilel-hla <ilel-hla@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/08 18:16:32 by ilel-hla          #+#    #+#             */
/*   Updated: 2025/10/29 16:55:00 by ilel-hla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

int	count_walls(char **map, int y, int x)
{
	int	i;

	i = 0;
	if (map[y][x - 1] == '1')
		i++;
	if (map[y][x + 1] == '1')
		i++;
	if (map[y - 1][x] == '1')
		i++;
	if (map[y + 1][x] == '1')
		i++;
	return (i);
}

void	check_door(t_cub *cub, int y, int x, int width)
{
	int	walls;

	if (y == 0 || x == 0 || y == cub->map_height - 1 || x == width - 1)
		ft_error(cub, NULL, "Door on map border is invalid\n", -1);
	walls = count_walls(cub->map, y, x);
	if (!((cub->map[y][x - 1] == '1' && cub->map[y][x + 1] == '1')
		|| (cub->map[y - 1][x] == '1' && cub->map[y + 1][x] == '1')
		|| (walls >= 3)))
		ft_error(cub, NULL, "Invalid door placement\n", -1);
}

int	check_valid_doors(t_cub *cub)
{
	int	y;
	int	x;
	int	width;

	y = 0;
	while (cub->map && cub->map[y])
	{
		width = ft_strlen(cub->map[y]);
		x = 0;
		while (x < width)
		{
			if (cub->map[y][x] == 'D')
				check_door(cub, y, x, width);
			x++;
		}
		y++;
	}
	return (1);
}

int	is_door(t_cub *cub, t_ray *ray)
{
	int	map_x;
	int	map_y;

	if (ray->hit_vertical)
	{
		map_x = (int)(ray->wall_v_x / TILE_SIZE);
		map_y = (int)(ray->wall_v_y / TILE_SIZE);
		if (ray->fac_lef)
			map_x -= 1;
	}
	else
	{
		map_x = (int)(ray->wall_h_x / TILE_SIZE);
		map_y = (int)(ray->wall_h_y / TILE_SIZE);
		if (ray->fac_up)
			map_y -= 1;
	}
	if (map_x < 0 || map_x >= cub->map_width
		|| map_y < 0 || map_y >= cub->map_height)
		return (0);
	if (cub->map[map_y][map_x] == 'D')
		return (1);
	return (0);
}

int	tex_help_n(t_img *tex, double wall_hit)
{
	int	tx;

	tx = (int)(wall_hit * tex->width);
	if (tx < 0)
		tx = 0;
	if (tx >= tex->width)
		tx = tex->width - 1;
	return (tx);
}
