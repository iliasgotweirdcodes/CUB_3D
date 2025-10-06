/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_set_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youmoumn <youmoumn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 10:21:31 by youmoumn          #+#    #+#             */
/*   Updated: 2025/10/06 10:44:25 by youmoumn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

void	ft_set_dir(t_cub *cub)
{
	if (cub->trend == 'N')
		cub->dir = ft_to_rad(270);
	else if (cub->trend == 'S')
		cub->dir = ft_to_rad(90);
	else if (cub->trend == 'W')
		cub->dir = ft_to_rad(180);
	else if (cub->trend == 'E')
		cub->dir = ft_to_rad(0);
}

void	ft_set_line(t_cub *cub, double x_1, double y_1, int color)
{
	double	p_x;
	double	p_y;
	double	x_inc;
	double	y_inc;
	double	steps;

	p_x = cub->p_x;
	p_y = cub->p_y;
	if (fabs(x_1 - p_x) > fabs(y_1 - p_y))
		steps = fabs(x_1 - p_x);
	else
		steps = fabs(y_1 - p_y);
	x_inc = (x_1 - p_x) / (double)steps;
	y_inc = (y_1 - p_y) / (double)steps;
	while ((int)steps)
	{
		mlx_pixel_put(cub->mlx, cub->win, p_x, p_y, color);
		p_x += x_inc;
		p_y += y_inc;
		steps -= 1;
	}
}

void	ft_move_x(t_cub *cub, double next_px, int edg)
{
	if (ft_help_press(cub, next_px, cub->p_y, edg))
		cub->p_x = next_px;
	else
		next_px = cub->p_x;
}

int	press_x(t_cub *cub)
{
	mlx_destroy_window(cub->mlx, cub->win);
	exit(0);
}

int	clear_win(t_cub *cub)
{
	mlx_clear_window(cub->mlx, cub->win);
	return (1);
}
