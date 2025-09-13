/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_intersection.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ucfdev <ucfdev@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/08 11:17:47 by youmoumn          #+#    #+#             */
/*   Updated: 2025/09/13 23:38:21 by ucfdev           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

double ft_wall_H_dis(t_cub *cub, t_ray *ray)
{
    ray->H_distance = sqrt(pow((ray->wall_H_x - cub->p_x), 2) + pow((ray->wall_H_y - cub->p_y), 2));
    return (ray->H_distance);
}

double ft_wall_V_dis(t_cub *cub, t_ray *ray)
{
    ray->V_distance = sqrt(pow((ray->wall_V_x - cub->p_x), 2) + pow((ray->wall_V_y - cub->p_y), 2));
    return (ray->V_distance);
}


void    ft_small_dis(t_ray *ray)
{
    if (ray->H_distance > ray->V_distance)
        ray->Fdistance = ray->V_distance;
    else
        ray->Fdistance = ray->H_distance;
}

double	fix_ang(double angle)
{
	angle = fmod(angle, 2 * M_PI);
	if (angle < 0)
		angle = (2 * M_PI) + angle;
	return (angle);
}
void    ft_init_facing(t_cub *cub, t_ray *ray)
{
    // double dir_fix;
    // dir_fix = fix_ang(cub->dir);
    ray->fac_down = false;
    ray->fac_up = false;
    ray->fac_lef = false;
    ray->fac_right = false;
    ray->H_distance = INT_MAX;
    ray->V_distance = INT_MAX;
    ray->Fdistance = 0;
    if (cub->dir > 0 && cub->dir < M_PI)
        ray->fac_down = true;
    ray->fac_up = !ray->fac_down;
    if (cub->dir > 3 * M_PI / 2 || cub->dir < M_PI / 2)
        ray->fac_right = true;
    ray->fac_lef = !ray->fac_right;
}

void ft_insec_h(t_cub *cub, t_ray *ray)
{
    double step_x;
    double step_y;
    double next_step_x;
    double next_step_y;

    ray->wall_Hhity_in = floor(cub->p_y / TILE_SIZE) * TILE_SIZE;
    if (ray->fac_down)
        ray->wall_Hhity_in += TILE_SIZE;
    ray->wall_Hhitx_in = (cub->p_x + (ray->wall_Hhity_in - cub->p_y) / tan(cub->dir));
    step_y = TILE_SIZE;
    if (ray->fac_up)
        step_y *= -1;
    step_x = TILE_SIZE / tan(cub->dir);
    if(ray->fac_lef && step_x > 0)
        step_x *= -1;
    if (ray->fac_right && step_x < 0)
        step_x *= -1;
    next_step_x = ray->wall_Hhitx_in;
    next_step_y = ray->wall_Hhity_in;
    if(ray->fac_up)
        next_step_y--;
    while (next_step_x >= 0 && next_step_x < cub->width * TILE_SIZE && next_step_y >= 0 && next_step_y < cub->height * TILE_SIZE)
    {
        if(cub->map[(int)(next_step_y / TILE_SIZE)][(int)(next_step_x / TILE_SIZE)] == '1')
        {
            ray->wall_H_x = next_step_x;
            ray->wall_H_y = next_step_y;
            break;
        }
        else
        {
            next_step_x += step_x;
            next_step_y += step_y;
        }
    }
}

void    ft_insec_v(t_cub *cub, t_ray *ray)
{
    double step_x;
    double step_y;
    double next_step_x;
    double next_step_y;
    ray->wall_Vhitx_in = floor(cub->p_x / TILE_SIZE) * TILE_SIZE;
    if (ray->fac_right)
        ray->wall_Vhitx_in += TILE_SIZE;
    ray->wall_Vhity_in = (cub->p_y + (ray->wall_Vhitx_in - cub->p_x) * tan(cub->dir));
    step_x = TILE_SIZE;
    if (ray->fac_lef)
        step_x *= -1;
    step_y = TILE_SIZE * tan(cub->dir);
    if(ray->fac_up && step_y > 0)
        step_y *= -1;
    if (ray->fac_down && step_y < 0)
        step_y *= -1;
    next_step_x = ray->wall_Vhitx_in;
    next_step_y = ray->wall_Vhity_in;
    if(ray->fac_lef)
        next_step_x--;
    while (next_step_x >= 0 && next_step_x < cub->width * TILE_SIZE && next_step_y >= 0 && next_step_y < cub->height * TILE_SIZE)
    {
        if(cub->map[(int)(next_step_y / TILE_SIZE)][(int)(next_step_x / TILE_SIZE)] == '1')
        {
            ray->wall_V_x = next_step_x;
            ray->wall_V_y = next_step_y;
            break;
        }
        else
        {
            next_step_x += step_x;
            next_step_y += step_y;
        }
    }
}
