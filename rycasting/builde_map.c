/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builde_map.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youmoumn <youmoumn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 23:41:32 by youmoumn          #+#    #+#             */
/*   Updated: 2025/08/31 22:57:38 by youmoumn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"
double ft_convert(float dgr)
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
				cub->fov = ft_convert(60);
				cub->nb_ray = 6;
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
void ft_set_ang(t_cub *cub)
{
	serche_snwe(cub);
	if (cub->trend == 'N')
	{
		cub->p_ang = 45;
	}
	else if (cub->trend == 'S')
	{
		cub->p_ang = 45;
	}
	else if (cub->trend == 'W')
	{
		cub->p_ang = 45;
	}
	else if (cub->trend == 'E')
	{
		cub->p_ang = 45;
	}
}

void filexpm_to_image(t_cub *cub)
{
	int x = 32;
	int y = 32;
	cub->img = mlx_xpm_file_to_image(cub->mlx, "white.xpm", &x, &y);
	cub->img1 = mlx_xpm_file_to_image(cub->mlx, "black.xpm", &x, &y);
}
// void ft_set_ray(t_cub *cub)
// {
// 	int x = cub->p_x;
// 	int y = cub->p_y;
// 	while (1)
// 	{
// 		if (cub->map[(int)(y / 32)][(int)(x / 32)] == '1')
// 			break;
// 		mlx_pixel_put(cub->mlx, cub->win, x, y, 0x0000FF00);
// 		y--;
// 	}
// }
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
		// mimg_pix_put(g, p_x, p_y, 0x000000FF);
		mlx_pixel_put(cub->mlx, cub->win, p_x, p_y, 0x000000FF);
		p_x += x_inc;
		p_y += y_inc;
		steps -= 1;
	}
}
int presse_key(int keycode, t_cub *cub)
{
	// printf("&%d&\n", ft_iswall(cub));
	// printf("----%f\n", cub->p_ang);
	// printf("(%f -- %f), %f, %f \n", cub->p_y, cub->p_x, cub->p_y * cos(cub->p_ang), cub->p_x * sin(cub->p_ang));
	if (keycode == ESC)
	{
		mlx_destroy_window(cub->mlx, cub->win);
		exit(0);
	}
	else if (keycode == KEY_DOW)
	{
		// if (cub->map[(int)((cub->p_y + 1) * cos(cub->p_ang)) / 32][(int)(cub->p_x * sin(cub->p_ang)) /32] == '1')
		// 	return(0);
		// cub->p_x += cos(cub->p_ang);
		// cub->p_y += sin(cub->p_ang);
		printf("{%f}\n", cub->fov);
		if (cub->map[(int)(cub->p_y + 1) / 32][(int)(cub->p_x) / 32] == '1')
			return (0);
		cub->p_y++;
		// if (cub->map[(int)(cub->p_y * cos(cub->p_ang)) / 32][(int)((cub->p_x + 1) * sin(cub->p_ang)) /32] == '1')
		// 	return(0);
	}
	else if (keycode == KEY_LEF)
	{
		// cub->p_x += cos(cub->p_ang + M_PI_2);
		// cub->p_y += sin(cub->p_ang + M_PI_2);
		printf("{%f}\n", cub->fov);
		if (cub->map[(int)(cub->p_y) / 32][(int)(cub->p_x - 1) / 32] == '1')
			return (0);
		cub->p_x--;
	}
	else if (keycode == KEY_RIG)
	{
		// cub->p_x += cos(cub->p_ang - M_PI_2);
		// cub->p_y += sin(cub->p_ang - M_PI_2);
		printf("{%f}\n", cub->fov);
		if (cub->map[(int)(cub->p_y) / 32][(int)(cub->p_x + 1) / 32] == '1')
			return (0);
		cub->p_x++;
	}
	else if (keycode == KEY_UP)
	{
		// if (cub->map[(int)(cub->p_y * cos(cub->p_ang)) / 32][(int)((cub->p_x - 1) * sin(cub->p_ang)) /32] == '1')
		// 	return(0);
		// cub->p_x -= cos(cub->p_ang);
		// if (cub->map[(int)((cub->p_y - 1) * cos(cub->p_ang)) / 32][(int)(cub->p_x * sin(cub->p_ang)) /32] == '1')
		// 	return(0);
		// cub->p_y -= sin(cub->p_ang);
		printf("{%f}\n", cub->fov);
		if (cub->map[(int)(cub->p_y - 1) / 32][(int)(cub->p_x) / 32] == '1')
			return (0);
		cub->p_y--;
	}
	applly_map(cub, cub->p_x, cub->p_y);
	return (0);
}
void applly_map(t_cub *cub, int x, int y)
{
	int i = 0;
	int j;
	filexpm_to_image(cub);
	// ft_set_ray(cub);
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
				// ft_set_ray(cub);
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
	for (int i = 0; i <= 30; i += 3){
		ft_set_line(cub, 10 + i, 10);
	}
}
