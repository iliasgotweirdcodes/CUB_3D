/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_help.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youmoumn <youmoumn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/14 15:51:55 by youmoumn          #+#    #+#             */
/*   Updated: 2025/09/14 19:12:08 by youmoumn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

double ft_wall_H_dis(t_cub *cub, t_ray *ray)
{
    if (ray->wall_H_x == 0 && ray->wall_H_y == 0)
        return (INT_MAX);
    ray->H_distance = sqrt(pow((ray->wall_H_x - cub->p_x), 2) + pow((ray->wall_H_y - cub->p_y), 2));
    return (ray->H_distance);
}

double ft_wall_V_dis(t_cub *cub, t_ray *ray)
{
    if (ray->wall_V_x == 0 && ray->wall_V_y == 0)
        return (INT_MAX);
    ray->V_distance = sqrt(pow((ray->wall_V_x - cub->p_x), 2) + pow((ray->wall_V_y - cub->p_y), 2));
    return (ray->V_distance);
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