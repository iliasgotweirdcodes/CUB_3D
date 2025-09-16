/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builde_map.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youmoumn <youmoumn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 23:41:32 by youmoumn          #+#    #+#             */
/*   Updated: 2025/09/16 13:56:57 by youmoumn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"
double ft_to_rad(double dgr)
{
	return (dgr * (M_PI / 180));
}
void serche_snwe(t_cub *cub)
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
				cub->fov = ft_to_rad(60);
				cub->nb_ray = 10;
				cub->step = cub->fov / cub->nb_ray;
				cub->p_x = j * TILE_SIZE + 16;
				cub->p_y = i * TILE_SIZE + 16;
				cub->trend = cub->map[i][j];
				cub->map[i][j] = '0';
			}
			j++;
		}
		i++;
	}
}

void ft_set_fov(t_cub *cub)
{
	int i;

	cub->start_angle = cub->dir - (cub->fov / 2);
	cub->angle_step = (cub->fov) / (cub->nb_ray - 1);
	i = 0;
	while (i < cub->nb_ray)
	{
		cub->ray_angle_step = cub->start_angle + i * cub->angle_step;
		i++;
	}
}

void filexpm_to_image(t_cub *cub)
{
	int x = TILE_SIZE;
	int y = TILE_SIZE;
	cub->img = mlx_xpm_file_to_image(cub->mlx, "white.xpm", &x, &y);
	cub->img1 = mlx_xpm_file_to_image(cub->mlx, "black.xpm", &x, &y);
}


void applly_map(t_cub *cub, int x, int y, t_ray *ray)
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
				mlx_put_image_to_window(cub->mlx, cub->win, cub->img, j * TILE_SIZE, i * TILE_SIZE);
			}
			else if (cub->map[i][j] == '0')
			{
				mlx_put_image_to_window(cub->mlx, cub->win, cub->img1, j * TILE_SIZE, i * TILE_SIZE);
			}
			else
			{
				mlx_pixel_put(cub->mlx, cub->win, x - 1, y - 1, 0x0000FF00);
				mlx_pixel_put(cub->mlx, cub->win, x, y - 1, 0x0000FF00);
				mlx_pixel_put(cub->mlx, cub->win, x + 1, y - 1, 0x0000FF00);
				//
				mlx_pixel_put(cub->mlx, cub->win, x - 1, y, 0x0000FF00);
				mlx_pixel_put(cub->mlx, cub->win, x, y, 0x0000FF00);
				mlx_pixel_put(cub->mlx, cub->win, x + 1, y, 0x0000FF00);
				//
				mlx_pixel_put(cub->mlx, cub->win, x - 1, y + 1, 0x0000FF00);
				mlx_pixel_put(cub->mlx, cub->win, x, y + 1, 0x0000FF00);
				mlx_pixel_put(cub->mlx, cub->win, x + 1, y + 1, 0x0000FF00);
			}
			for(int x = 0; x <= TILE_SIZE; x++) {
				for(int y = 0; y <= TILE_SIZE; y++){
					if (y % TILE_SIZE == 0 || x % TILE_SIZE == 0)
						mlx_pixel_put(cub->mlx, cub->win, x + j * TILE_SIZE, y + i * TILE_SIZE, 0x00FF0000);
				}
			}
			j++;
		}
		i++;
	}
	(void)ray;
	// printf("%f %f\n", ray->wall_H_x, ray->wall_H_y);
	// if (ray->hit_vertical)
    // 	ft_set_line(cub, ray->wall_V_x, ray->wall_V_y, 0x0000FF00);
	// else
   	// 	ft_set_line(cub, ray->wall_H_x, ray->wall_H_y, 0x000000FF);
}


