/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_help.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youmoumn <youmoumn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/14 15:51:55 by youmoumn          #+#    #+#             */
/*   Updated: 2025/09/18 14:25:44 by youmoumn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

void ft_wall_H_dis(t_cub *cub, t_ray *ray)
{
    ray->H_distance = sqrt(pow((ray->wall_H_x - cub->p_x), 2) + pow((ray->wall_H_y - cub->p_y), 2));
}

void ft_wall_V_dis(t_cub *cub, t_ray *ray)
{
    ray->V_distance = sqrt(pow((ray->wall_V_x - cub->p_x), 2) + pow((ray->wall_V_y - cub->p_y), 2));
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
    if (ray->H_distance < ray->V_distance)
    {
        ray->Fdistance = ray->H_distance;
        ray->wall_FX = ray->wall_H_x;
        ray->wall_FY = ray->wall_H_y;
        ray->hit_vertical = false;
    }
}
