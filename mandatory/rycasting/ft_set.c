/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_set.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youmoumn <youmoumn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 10:21:31 by youmoumn          #+#    #+#             */
/*   Updated: 2025/10/18 11:17:42 by youmoumn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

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

void	ft_move_x(t_cub *cub, double next_px, int edg)
{
	if (ft_help_press(cub, next_px, cub->p_y, edg))
		cub->p_x = next_px;
	else
		next_px = cub->p_x;
}

void	ft_init_all(t_ray *ray)
{
	ray->wall_h_x = INT_MAX;
	ray->wall_h_y = INT_MAX;
	ray->wall_v_x = INT_MAX;
	ray->wall_v_y = INT_MAX;
	ray->h_distance = INT_MAX;
	ray->v_distance = INT_MAX;
	ray->hit_vertical = false;
}

void	ft_help_init(t_ray *ray, t_cub *cub)
{
	ft_init_all(ray);
	ft_init_facing(ray);
	ft_insec_v(cub, ray);
	ft_insec_h(cub, ray);
	ft_wall_v_dis(cub, ray);
	ft_wall_h_dis(cub, ray);
	ft_small_dis(ray);
	ft_draw_wall(cub, ray);
}

int	ft_help_norme(t_cub *cub)
{
	cub->key = malloc(sizeof(t_key));
	if (!cub->key)
	{
		free_cub(cub);
		return (1);
	}
	ft_help_main_norm(cub);
	return (0);
}
