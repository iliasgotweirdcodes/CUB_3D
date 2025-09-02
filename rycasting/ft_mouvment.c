/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_mouvment.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youmoumn <youmoumn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/02 14:42:51 by youmoumn          #+#    #+#             */
/*   Updated: 2025/09/02 16:38:40 by youmoumn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

int presse_key(int keycode, t_cub *cub)
{
	if (keycode == ESC)
	{
		mlx_destroy_window(cub->mlx, cub->win);
		exit(0);
	}
	else if (keycode == KEY_S)
	{
		if (cub->map[(int)(cub->p_y + 1) / 32][(int)(cub->p_x) / 32] == '1')
			return (0);
		cub->p_x -= cos(cub->dir);
		cub->p_y -= sin(cub->dir);
	}
	else if (keycode == KEY_W)
	{
		if (cub->map[(int)(cub->p_y - 1) / 32][(int)(cub->p_x) / 32] == '1')
			return (0);
		cub->p_y += sin(cub->dir) * 2;
		cub->p_x += cos(cub->dir) * 2;
	}
	else if (keycode == KEY_A)
	{
		if (cub->map[(int)(cub->p_y) / 32][(int)(cub->p_x - 1) / 32] == '1')
			return (0);
		cub->p_x -= -cos(cub->dir);
		cub->p_y -= sin(cub->dir);
	}
	else if (keycode == KEY_D)
	{
		if (cub->map[(int)(cub->p_y) / 32][(int)(cub->p_x + 1) / 32] == '1')
			return (0);
		cub->p_y++;
		//cub->p_x += cos(cub->dir);
		//cub->p_y += sin(cub->dir);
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