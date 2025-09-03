/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_mouvment.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youmoumn <youmoumn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/02 14:42:51 by youmoumn          #+#    #+#             */
/*   Updated: 2025/09/03 23:09:42 by youmoumn         ###   ########.fr       */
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
		if (cub->map[(int)(cub->p_y + 1) / 32][(int)(cub->p_x) / 32] == '1')
			return (0);
		cub->p_x = next_px;
		cub->p_y = next_py;
	}
	else if (keycode == KEY_W)
	{
		next_px = cub->p_x - cos(cub->dir);
		next_py = cub->p_y - sin(cub->dir);
		if (cub->map[(int)(cub->p_y - 1) / 32][(int)(cub->p_x) / 32] == '1')
			return (0);
		cub->p_x = next_px;
		cub->p_y = next_py;
	}
	else if (keycode == KEY_A)
	{
		next_px = cub->p_x - cos(cub->dir);
		next_py = cub->p_y + sin(cub->dir);
		if (cub->map[(int)(cub->p_y) / 32][(int)(cub->p_x - 1) / 32] == '1')
			return (0);
		cub->p_x = next_px;;
		cub->p_y = next_py;
	}
	else if (keycode == KEY_D)
	{
		next_px = cub->p_x + cos(cub->dir);
		next_py = cub->p_y - sin(cub->dir);
		if (cub->map[(int)(cub->p_y) / 32][(int)(cub->p_x + 1) / 32] == '1')
			return (0);
		cub->p_x = next_px;
		cub->p_y = next_py;
	}
	else if (keycode == KEY_LEF)
	{
		printf("L\n");
	}
	else if (keycode == KEY_RIG)
	{
		printf("\n");
	}
	applly_map(cub, cub->p_x, cub->p_y);
	return (0);
}