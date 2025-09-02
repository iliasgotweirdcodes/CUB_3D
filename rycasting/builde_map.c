/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builde_map.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youmoumn <youmoumn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 23:41:32 by youmoumn          #+#    #+#             */
/*   Updated: 2025/09/02 16:02:31 by youmoumn         ###   ########.fr       */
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
				// cub->p_ang = 45 * (M_PI / 180);
				cub->fov = ft_to_rad(60);
				cub->nb_ray = 10;
				cub->step = cub->fov / cub->nb_ray;
				cub->p_x = j * 32 + 16;
				cub->p_y = i * 32 + 16;
				cub->trend = cub->map[i][j];
				cub->map[i][j] = '0';
				// return;
			}
			j++;
		}
		i++;
	}
}

void ft_set_fov(t_cub *cub)
{
    double start_angle;
    double end_angle;
    double angle_step;
    int i;

    start_angle = cub->dir - (cub->fov / 2);
    end_angle = cub->dir + (cub->fov / 2);
	angle_step = (cub->fov) / (cub->nb_ray - 1);
    i = 0;
    while (i < cub->nb_ray)
    {
		cub->ray_angle = start_angle + i * angle_step;
        i++;
    }
}


void filexpm_to_image(t_cub *cub)
{
	int x = 32;
	int y = 32;
	cub->img = mlx_xpm_file_to_image(cub->mlx, "white.xpm", &x, &y);
	cub->img1 = mlx_xpm_file_to_image(cub->mlx, "black.xpm", &x, &y);
}
 void ft_set_ray(t_cub *cub)
 {
 	int x = cub->p_x;
 	int y = cub->p_y;
 	while (1)
 	{
 		if (cub->map[(int)(y / 32)][(int)(x / 32)] == '1')
 			break;
 	}
 }
void ft_set_line(t_cub *cub, double x_1, double y_1)
{
	double	p_x;
	double	p_y;
	double	x_inc;
	double	y_inc;
	double	steps;

	p_x = cub->p_x;
	p_y = cub->p_y;
	if (fabs(x_1 - p_x) > fabs(y_1 - p_y))
		steps = fabs(x_1 - p_x);
	else
		steps = fabs(y_1 - p_y);
	x_inc = (x_1 - p_x) / (double)steps;
	y_inc = (y_1 - p_y) / (double)steps;
	while ((int)steps)
	{
		mlx_pixel_put(cub->mlx, cub->win, p_x, p_y, 0x000000FF);
		p_x += x_inc;
		p_y += y_inc;
		steps -= 1;
	}
}

void applly_map(t_cub *cub, int x, int y)
{
	int i = 0;
	int j;
	filexpm_to_image(cub);
	// ft_set_ray(cub);
	//ft_set_dir(cub);
	//ft_set_fov(cub);
	while (cub->map[i])
	{
		j = 0;
		while (cub->map[i][j])
		{
			if (cub->map[i][j] == '1')
			{
				mlx_put_image_to_window(cub->mlx, cub->win, cub->img, j * 32, i * 32);
			}
			else if (cub->map[i][j] == '0')
			{
				mlx_put_image_to_window(cub->mlx, cub->win, cub->img1, j * 32, i * 32);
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
			j++;
		}
		i++;
	}
	ft_set_dir(cub);
	ft_set_fov(cub);
	//printf("{%f}\n", cub->ray_angle);
	int h = 0;
	while (h <= cub->weith)
	{
		if (cub->map[(int)(cub->p_y / 32)][(int)(cub->p_x / 32)] == '1')
			break;
		ft_set_line(cub, 0 , h * 32);
		h++;
	}
}
