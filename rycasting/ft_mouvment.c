/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_mouvment.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youmoumn <youmoumn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/02 14:42:51 by youmoumn          #+#    #+#             */
/*   Updated: 2025/09/02 15:30:02 by youmoumn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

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
	else if (keycode == KEY_S)
	{
		// if (cub->map[(int)((cub->p_y + 1) * cos(cub->p_ang)) / 32][(int)(cub->p_x * sin(cub->p_ang)) /32] == '1')
		// 	return(0);
		// cub->p_x += cos(cub->p_ang);
		// cub->p_y += sin(cub->p_ang);
		//printf("{%f}\n", cub->fov);
		if (cub->map[(int)(cub->p_y + 1) / 32][(int)(cub->p_x) / 32] == '1')
			return (0);
		cub->p_y++;
		// if (cub->map[(int)(cub->p_y * cos(cub->p_ang)) / 32][(int)((cub->p_x + 1) * sin(cub->p_ang)) /32] == '1')
		// 	return(0);
	}
	else if (keycode == KEY_A)
	{
		// cub->p_x += cos(cub->p_ang + M_PI_2);
		// cub->p_y += sin(cub->p_ang + M_PI_2);
		//printf("{%f}\n", cub->fov);
		if (cub->map[(int)(cub->p_y) / 32][(int)(cub->p_x - 1) / 32] == '1')
			return (0);
		cub->p_x--;
	}
	else if (keycode == KEY_D)
	{
		// cub->p_x += cos(cub->p_ang - M_PI_2);
		// cub->p_y += sin(cub->p_ang - M_PI_2);
		//printf("{%f}\n", cub->fov);
		if (cub->map[(int)(cub->p_y) / 32][(int)(cub->p_x + 1) / 32] == '1')
			return (0);
		cub->p_x++;
	}
	else if (keycode == KEY_W)
	{
		// if (cub->map[(int)(cub->p_y * cos(cub->p_ang)) / 32][(int)((cub->p_x - 1) * sin(cub->p_ang)) /32] == '1')
		// 	return(0);
		// cub->p_x -= cos(cub->p_ang);
		// if (cub->map[(int)((cub->p_y - 1) * cos(cub->p_ang)) / 32][(int)(cub->p_x * sin(cub->p_ang)) /32] == '1')
		// 	return(0);
		// cub->p_y -= sin(cub->p_ang);
		//printf("{%f}\n", cub->fov);
		if (cub->map[(int)(cub->p_y - 1) / 32][(int)(cub->p_x) / 32] == '1')
			return (0);
		//cub->p_y--;
		cub->p_y -= sin(cub->dir);
		cub->p_x -= cos(cub->dir);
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