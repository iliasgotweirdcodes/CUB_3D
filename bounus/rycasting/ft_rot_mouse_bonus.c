/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_rot_mouse_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youmoumn <youmoumn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/26 11:55:40 by youmoumn          #+#    #+#             */
/*   Updated: 2025/09/26 19:47:38 by youmoumn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"


int ft_move_mouse(int x, int y, t_cub *cub)
{
	int delta;
	cub->center_x = cub->width / 2;
	cub->center_y = cub->height / 2;

	
	delta = x - cub->center_x;
	if (x >= 0 && x < cub->width && y >= 0 && y < cub->height)
	{
		cub->dir += ft_to_rad((delta * 0.5) / 5);
		mlx_mouse_move(cub->mlx, cub->win, cub->center_x, cub->center_y);
		cub->prev_mouse_x = x;
	}
    return (0);
}


