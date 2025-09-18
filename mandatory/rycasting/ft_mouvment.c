/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_mouvment.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youmoumn <youmoumn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/02 14:42:51 by youmoumn          #+#    #+#             */
/*   Updated: 2025/09/18 16:08:26 by youmoumn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

int presse_key(int keycode, t_cub *cub)
{
	double next_px;
	double next_py;
	double new_dir;
	double speed = 5;
	new_dir = fix_ang(cub->dir);
	if (keycode == ESC)
	{
		mlx_destroy_window(cub->mlx, cub->win);
		exit(0);
	}
	if (keycode == KEY_S)
	{
		next_px = cub->p_x - cos(new_dir) * speed;
		next_py = cub->p_y - sin(new_dir) * speed;
		if (cub->map[(int)(next_py) / TILE_SIZE][(int)(next_px) / TILE_SIZE] != '1')
		{
			cub->p_x = next_px;
			cub->p_y = next_py;
		}
	}
	if (keycode == KEY_W)
	{
		next_px = cub->p_x + cos(new_dir) * speed;
		next_py = cub->p_y + sin(new_dir) * speed;
		if (cub->map[(int)(next_py) / TILE_SIZE][(int)(next_px) / TILE_SIZE] != '1')
		{
			cub->p_x = next_px;
			cub->p_y = next_py;
		}
	}
	if (keycode == KEY_A)
	{
		next_px = cub->p_x + sin(new_dir) * speed;
		next_py = cub->p_y - cos(new_dir) * speed;
		if (cub->map[(int)(next_py) / TILE_SIZE][(int)(next_px) / TILE_SIZE] != '1')
		{
			cub->p_x = next_px;
			cub->p_y = next_py;
		}
	}
	if (keycode == KEY_D)
	{
		next_px = cub->p_x - sin(new_dir) * speed;
		next_py = cub->p_y + cos(new_dir) * speed;
		if (cub->map[(int)(next_py) / TILE_SIZE][(int)(next_px) / TILE_SIZE] != '1')
		{
			cub->p_x = next_px;
			cub->p_y = next_py;
		}
	}
	if (keycode == KEY_LEF)
	{
		cub->dir -= ft_to_rad(1) * speed;
	}
	if (keycode == KEY_RIG)
	{
		cub->dir += ft_to_rad(1) * speed;
	}
	return (0);
}
