/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_help_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youmoumn <youmoumn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/14 15:51:55 by youmoumn          #+#    #+#             */
/*   Updated: 2025/09/27 18:19:46 by youmoumn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

void	ft_wall_h_dis(t_cub *cub, t_ray *ray)
{
	ray->h_distance = sqrt(pow((ray->wall_h_x - cub->p_x), 2) \
	+ pow((cub->p_y - ray->wall_h_y), 2));
}

void	ft_wall_v_dis(t_cub *cub, t_ray *ray)
{
	ray->v_distance = sqrt(pow((ray->wall_v_x - cub->p_x), 2) \
	+ pow((cub->p_y - ray->wall_v_y), 2));
}

void	ft_small_dis(t_ray *ray)
{
	if (ray->h_distance > ray->v_distance)
	{
		ray->fdistance = ray->v_distance;
		ray->wall_fx = ray->wall_v_x;
		ray->wall_fy = ray->wall_v_y;
		ray->hit_vertical = true;
	}
	else
	{
		ray->fdistance = ray->h_distance;
		ray->wall_fx = ray->wall_h_x;
		ray->wall_fy = ray->wall_h_y;
		ray->hit_vertical = false;
	}
}
