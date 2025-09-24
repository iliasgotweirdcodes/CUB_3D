/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_help_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youmoumn <youmoumn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/14 15:51:55 by youmoumn          #+#    #+#             */
/*   Updated: 2025/09/24 15:30:25 by youmoumn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

void ft_wall_H_dis(t_cub *cub, t_ray *ray)
{
    ray->H_distance = sqrt(pow((ray->wall_H_x - cub->p_x), 2) + pow((cub->p_y - ray->wall_H_y), 2));
}

void ft_wall_V_dis(t_cub *cub, t_ray *ray)
{
    ray->V_distance = sqrt(pow((ray->wall_V_x - cub->p_x), 2) + pow((cub->p_y - ray->wall_V_y), 2));
}


void    ft_small_dis(t_ray *ray)
{
    if (ray->H_distance > ray->V_distance)
    {
        ray->Fdistance = ray->V_distance;
        ray->wall_FX = ray->wall_V_x;
        ray->wall_FY = ray->wall_V_y;
        ray->hit_vertical = true;
    }
    else
    {
        ray->Fdistance = ray->H_distance;
        ray->wall_FX = ray->wall_H_x;
        ray->wall_FY = ray->wall_H_y;
        ray->hit_vertical = false;
    }
}
