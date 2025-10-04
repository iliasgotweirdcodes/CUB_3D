/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_help_move_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youmoumn <youmoumn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/04 16:56:15 by youmoumn          #+#    #+#             */
/*   Updated: 2025/10/04 17:38:10 by youmoumn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

void	ft_move_y(t_cub *cub, double next_py, int edg)
{
	if (ft_help_press(cub, cub->p_x, next_py, edg))
		cub->p_y = next_py;
	else
		next_py = cub->p_y;
}

void	ft_move_s(t_cub *cub, double next_px, double next_py, double new_dir)
{
	if (cub->key->s)
	{
		next_px = cub->p_x - cos(new_dir) * 5;
		next_py = cub->p_y - sin(new_dir) * 5;
		ft_move_x(cub, next_px, 8);
		ft_move_y(cub, next_py, 8);
	}
}

void	ft_move_w(t_cub *cub, double next_px, double next_py, double new_dir)
{
	if (cub->key->w)
	{
		next_px = cub->p_x + cos(new_dir) * 5;
		next_py = cub->p_y + sin(new_dir) * 5;
		ft_move_x(cub, next_px, 8);
		ft_move_y(cub, next_py, 8);
	}
}

void	ft_move_a(t_cub *cub, double next_px, double next_py, double new_dir)
{
	if (cub->key->a)
	{
		next_px = cub->p_x + sin(new_dir) * 5;
		next_py = cub->p_y - cos(new_dir) * 5;
		ft_move_x(cub, next_px, 8);
		ft_move_y(cub, next_py, 8);
	}
}

void	ft_move_d(t_cub *cub, double next_px, double next_py, double new_dir)
{
	if (cub->key->d)
	{
		next_px = cub->p_x - sin(new_dir) * 5;
		next_py = cub->p_y + cos(new_dir) * 5;
		ft_move_x(cub, next_px, 8);
		ft_move_y(cub, next_py, 8);
	}
}
