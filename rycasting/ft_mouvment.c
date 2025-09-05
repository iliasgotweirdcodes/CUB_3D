/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_mouvment.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youmoumn <youmoumn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/02 14:42:51 by youmoumn          #+#    #+#             */
/*   Updated: 2025/09/06 00:40:44 by youmoumn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

int presse_key(int keycode, t_cub *cub)
{
	double next_px;
	double next_py;
	if (keycode == ESC)
	{
		mlx_destroy_window(cub->mlx, cub->win);
		exit(0);
	}
	else if (keycode == KEY_S)
	{
		next_px = cub->p_x + cos(cub->dir);
		next_py = cub->p_y + sin(cub->dir);
		if (cub->map[(int)(next_py) / 32][(int)(next_px) / 32] != '1')
		{
			cub->p_x = next_px;
			cub->p_y = next_py;
		}
	}
	else if (keycode == KEY_W)
	{
		next_px = cub->p_x - cos(cub->dir);
		next_py = cub->p_y - sin(cub->dir);
		if (cub->map[(int)(next_py) / 32][(int)(next_px) / 32] != '1')
		{
			cub->p_x = next_px;
			cub->p_y = next_py;
		}
		printf("^%f^\n", cub->dir);

	}
	else if (keycode == KEY_A)
	{
		next_px = cub->p_x - sin(cub->dir);
		next_py = cub->p_y + cos(cub->dir);
		if (cub->map[(int)(next_py) / 32][(int)(next_px) / 32] != '1')
		{
			cub->p_x = next_px;
			cub->p_y = next_py;
		}
	}
	else if (keycode == KEY_D)
	{
		next_px = cub->p_x + sin(cub->dir);
		next_py = cub->p_y - cos(cub->dir);
		if (cub->map[(int)(next_py) / 32][(int)(next_px) / 32] != '1')
		{
			cub->p_x = next_px;
			cub->p_y = next_py;
		}
	}
	else if (keycode == KEY_LEF)
	{
		cub->dir -= ft_to_rad(2);
		if (cub->dir < 0)
			cub->dir += 2 * M_PI;
		printf("^%f^\n", cub->dir);
	}
	else if (keycode == KEY_RIG)
	{
		cub->dir += ft_to_rad(2);
		if (cub->dir >= 2 * M_PI)
			cub->dir -= 2 * M_PI;
		printf("^%f^\n", cub->dir);
	}
	applly_map(cub, cub->p_x, cub->p_y);
	return (0);
}
