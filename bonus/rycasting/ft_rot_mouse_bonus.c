/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_rot_mouse_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youmoumn <youmoumn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/26 11:55:40 by youmoumn          #+#    #+#             */
/*   Updated: 2025/10/18 11:01:38 by youmoumn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

int	ft_move_mouse(int x, int y, t_cub *cub)
{
	if (x >= 0 && x < cub->width && y >= 0 && y < cub->height)
	{
		if (x > cub->mouse_x)
			cub->dir += ft_to_rad(1);
		else if (x < cub->mouse_x)
			cub->dir -= ft_to_rad(1);
		cub->mouse_x = x;
		cub->mouse_y = y;
	}
	return (0);
}

int	ft_help_normi(t_cub *cub)
{
	cub->key = malloc(sizeof(t_key));
	if (!cub->key)
	{
		free_cub(cub);
		return (1);
	}
	cub->width = 1200;
	cub->height = 600;
	serche_snwe(cub);
	ft_set_dir(cub);
	ft_init_key(cub);
	return (0);
}
