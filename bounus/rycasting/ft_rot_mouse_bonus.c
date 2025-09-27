/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_rot_mouse_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youmoumn <youmoumn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/26 11:55:40 by youmoumn          #+#    #+#             */
/*   Updated: 2025/09/27 18:08:27 by youmoumn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

int	ft_move_mouse(int x, int y, t_cub *cub)
{
	if (x >= 0 && x < cub->width && y >= 0 && y < cub->height)
	{
		if (x > cub->mouse_x)
			cub->dir += ft_to_rad(1.5);
		else if (x < cub->mouse_x)
			cub->dir -= ft_to_rad(1.5);
		cub->mouse_x = x;
		cub->mouse_y = y;
	}
	return (0);
}
