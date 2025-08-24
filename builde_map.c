/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builde_map.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ucfdev <ucfdev@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/21 11:32:11 by ucfdev            #+#    #+#             */
/*   Updated: 2025/08/24 01:07:15 by ucfdev           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

void filexpm_to_image(t_cub *cub)
{
	int x = 32;
	int y = 32;
	cub->img = mlx_xpm_file_to_image(cub->mlx, "white.xpm", &y, &x);
}
int serche_snwe(t_cub *cub)
{
	int j;
	int i;
	i = 0;
	while (cub->map[i])
	{
		j = 0;
		while (cub->map[i][j])
		{
			if (cub->map[i][j] == 'N' || cub->map[i][j] == 'E' ||
				cub->map[i][j] == 'W' || cub->map[i][j] == 'S')
			{
				cub->p_x = i;
				cub->p_y = j;
				cub->trend = cub->map[i][j];
				return (1);
			}
			j++;
		}
		i++;
	}
	return (0);
}

void find_player_pos(t_cub *cub)
{
	serche_snwe(cub);
	if (cub->trend == 'N')
	{
		cub->dir_x = 0;
		cub->dir_y = -1;
	}
	else if (cub->trend == 'S')
	{
		cub->dir_x = 0;
		cub->dir_y = +1;
	}
	else if (cub->trend == 'W')
	{
		cub->dir_x = -1;
		cub->dir_y = 0;
	}
	else if (cub->trend == 'E')
	{
		cub->dir_x = +1;
		cub->dir_y = 0;
	}
}

void applly_map(t_cub *cub)
{
	int i = 0;
	int j;
	filexpm_to_image(cub);
	while (cub->map[i])
	{
		j = 0;
		while (cub->map[i][j])
		{
			if (cub->map[i][j] == '1')
			{
				mlx_put_image_to_window(cub->mlx, cub->win, cub->img, i, j);
			}
			j++;
		}
		i++;
	}
}