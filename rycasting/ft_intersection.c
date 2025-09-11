/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_intersection.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ucfdev <ucfdev@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/08 11:17:47 by youmoumn          #+#    #+#             */
/*   Updated: 2025/09/11 23:16:41 by ucfdev           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

double ft_wall_dis(t_cub *cub)
{
    cub->distance = sqrt((cub->wall_x - cub->p_x) * (cub->wall_x - cub->p_x) + ((cub->wall_x + cub->p_y) * ((cub->wall_x + cub->p_y))));
    return (cub->distance);
}
void    ft_face_ang(t_cub *cub)
{
    if (cub->dir > 0 && cub->dir < M_PI)
        cub->face_ang = 1;
    else if (cub->dir > M_PI && cub->dir < 0)
        cub->face_ang = 2;
    else if (cub->dir > 3 * M_PI / 2 && cub->dir < M_PI / 2)
        cub->face_ang = 3;
    else if (cub->dir > M_PI / 2 && cub->dir < 3 * M_PI / 2)
        cub->face_ang = 4;
}
void ft_insec_h(t_cub *cub)
{
    double step_x;
    double step_y;
    double next_step_x;
    double next_step_y;

    cub->wall_hitx_in = floorl(cub->p_y / TILE_SIZE) * TILE_SIZE;
    cub->wall_hity_in = (cub->p_x + (cub->wall_hity_in - cub->p_y) / tan(cub->dir));
    step_y = TILE_SIZE;
    step_x = TILE_SIZE / tan(cub->dir);
    if (cub->dir > 0 && cub->dir < M_PI)
        cub->wall_hity_in += TILE_SIZE;
    else if (cub->dir > M_PI && cub->dir < 2 * M_PI)
        step_y *= -1;
    else if ((cub->dir < M_PI / 2 || cub->dir > 3 * M_PI / 2) && step_x < 0)
        step_x *= -1;
    else if ((cub->dir > M_PI / 2 && cub->dir < 3 * M_PI / 2) && step_x > 0)
        step_x *= -1;
    next_step_x = cub->wall_hitx_in;
    next_step_y = cub->wall_hity_in;
    while (next_step_x >= 0 && next_step_x <= cub->height * TILE_SIZE && next_step_y >= 0 && next_step_y <= cub->width * TILE_SIZE)
    {
        if (cub->map[(int)next_step_x / TILE_SIZE][(int)next_step_y / TILE_SIZE] == '1')
        {
            printf("::::\n");
            cub->wall_x = next_step_x;
            cub->wall_y = next_step_y;
            break;
        }
        else
        {
            next_step_x += step_x;
            next_step_y += step_y;
        }
    }
}

// void    ft_insec_v(t_cub *cub)
// {
//     double step_x;
//     double step_y;
//     double next_step_x;
//     double next_step_y
// }