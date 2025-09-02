/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_set.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youmoumn <youmoumn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 10:21:31 by youmoumn          #+#    #+#             */
/*   Updated: 2025/09/02 16:18:01 by youmoumn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

void	ft_set_dir(t_cub *cub)
{
	if(cub->trend == 'N')
		cub->dir = ft_to_rad(90);
	else if(cub->trend == 'S')
		cub->dir = ft_to_rad(270);
	else if(cub->trend == 'W')
		cub->dir = ft_to_rad(180);
	else if (cub->trend == 'E')
		cub->dir = ft_to_rad(0);
	//cub->dir_x = cos(cub->dir);
	//cub->dir_y = sin(cub->dir);
}

//int presse_key(int keycode, t_cub *cub)
//{
//	// printf("&%d&\n", ft_iswall(cub));
//	// printf("----%f\n", cub->p_ang);
//	// printf("(%f -- %f), %f, %f \n", cub->p_y, cub->p_x, cub->p_y * cos(cub->p_ang), cub->p_x * sin(cub->p_ang));
//	if (keycode == ESC)
//	{
//		mlx_destroy_window(cub->mlx, cub->win);
//		exit(0);
//	}
//	else if (keycode == KEY_S)
//	{
//		// if (cub->map[(int)((cub->p_y + 1) * cos(cub->p_ang)) / 32][(int)(cub->p_x * sin(cub->p_ang)) /32] == '1')
//		// 	return(0);
//		// cub->p_x += cos(cub->p_ang);
//		// cub->p_y += sin(cub->p_ang);
//		//printf("{%f}\n", cub->fov);
//		if (cub->map[(int)(cub->p_y + 1) / 32][(int)(cub->p_x) / 32] == '1')
//			return (0);
//		cub->p_y++;
//		// if (cub->map[(int)(cub->p_y * cos(cub->p_ang)) / 32][(int)((cub->p_x + 1) * sin(cub->p_ang)) /32] == '1')
//		// 	return(0);
//	}
//	else if (keycode == KEY_A)
//	{
//		// cub->p_x += cos(cub->p_ang + M_PI_2);
//		// cub->p_y += sin(cub->p_ang + M_PI_2);
//		//printf("{%f}\n", cub->fov);
//		if (cub->map[(int)(cub->p_y) / 32][(int)(cub->p_x - 1) / 32] == '1')
//			return (0);
//		cub->p_x--;
//	}
//	else if (keycode == KEY_D)
//	{
//		// cub->p_x += cos(cub->p_ang - M_PI_2);
//		// cub->p_y += sin(cub->p_ang - M_PI_2);
//		//printf("{%f}\n", cub->fov);
//		if (cub->map[(int)(cub->p_y) / 32][(int)(cub->p_x + 1) / 32] == '1')
//			return (0);
//		cub->p_x++;
//	}
//	else if (keycode == KEY_W)
//	{
//		// if (cub->map[(int)(cub->p_y * cos(cub->p_ang)) / 32][(int)((cub->p_x - 1) * sin(cub->p_ang)) /32] == '1')
//		// 	return(0);
//		// cub->p_x -= cos(cub->p_ang);
//		// if (cub->map[(int)((cub->p_y - 1) * cos(cub->p_ang)) / 32][(int)(cub->p_x * sin(cub->p_ang)) /32] == '1')
//		// 	return(0);
//		// cub->p_y -= sin(cub->p_ang);
//		//printf("{%f}\n", cub->fov);
//		if (cub->map[(int)(cub->p_y - 1) / 32][(int)(cub->p_x) / 32] == '1')
//			return (0);
//		cub->p_y--;
//	}
//	else if (keycode == KEY_LEF)
//	{
//		printf("L\n");
//	}
//	else if (keycode == KEY_RIG)
//	{
//		printf("\n");
//	}
//	applly_map(cub, cub->p_x, cub->p_y);
//	return (0);
//}