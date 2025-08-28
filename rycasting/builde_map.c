/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builde_map.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youmoumn <youmoumn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/21 11:32:11 by ucfdev            #+#    #+#             */
/*   Updated: 2025/08/28 15:45:36 by youmoumn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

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
				cub->p_ang = 45 * (M_PI / 180);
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
void	ft_set_ray(t_cub *cub)
{
	int j;
	int i = 0;
	while(cub->map[i])
	{
		j = 0;
		while (cub->map[i][j])
		{
			if (cub->map[i][j] == 'N')
			{
				printf("LLLLL\n");
			}
			j++;
		}
		i++;
	}
}
int presse_key(int keycode, t_cub *cub)
{
	// printf("&%d&\n", ft_iswall(cub));
	//printf("----%f\n", cub->p_ang);
	// printf("(%f -- %f), %f, %f \n", cub->p_y, cub->p_x, cub->p_y * cos(cub->p_ang), cub->p_x * sin(cub->p_ang));
	ft_set_ray(cub);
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
		if (cub->map[(int)(cub->p_y ) / 32][(int)(cub->p_x - 1) / 32] == '1')
			return (0);
		cub->p_x--;
	}
	else if (keycode == KEY_RIG)
	{
		// cub->p_x += cos(cub->p_ang - M_PI_2);
		// cub->p_y += sin(cub->p_ang - M_PI_2);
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
				ft_set_ray(cub);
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
}
