/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_help.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youmoumn <youmoumn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/14 15:51:55 by youmoumn          #+#    #+#             */
/*   Updated: 2025/09/16 12:26:48 by youmoumn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

void ft_wall_H_dis(t_cub *cub, t_ray *ray)
{
    if (ray->wall_H_x != 0)
        ray->H_distance = sqrt(pow((ray->wall_H_x - cub->p_x), 2) + pow((ray->wall_H_y - cub->p_y), 2));
    else
        ray->H_distance = INFINITY;
}

void ft_wall_V_dis(t_cub *cub, t_ray *ray)
{
    if (ray->wall_V_x != 0)
        ray->V_distance = sqrt(pow((ray->wall_V_x - cub->p_x), 2) + pow((ray->wall_V_y - cub->p_y), 2));
    else
        ray->V_distance = INFINITY;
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

// void    ft_render3dwalls(t_cub * cub, t_ray *ray)
// {
//     int i = 0;
//     while (i < cub->nb_ray)
//     {
        
//     }
// }