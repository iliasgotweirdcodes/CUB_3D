/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_intersection.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youmoumn <youmoumn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/08 11:17:47 by youmoumn          #+#    #+#             */
/*   Updated: 2025/09/10 18:13:52 by youmoumn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

double ft_wall_dis(t_cub *cub)
{
    cub->distance = sqrt((cub->wall_x - cub->p_x) * (cub->wall_x - cub->p_x) + ((cub->wall_x + cub->p_y) * ((cub->wall_x + cub->p_y))));
    return (cub->distance);
}

void ft_insec_h(t_cub *cub)
{
    // double step_x;
    // double step_y;

    cub->wall_hitx_in = floorl(cub->p_y / TILE_SIZE) * TILE_SIZE;
    cub->wall_hity_in = ((cub->wall_hity_in - cub->p_y) / tan(cub->dir)) + cub->p_x;
    if (cub->dir > 0 && cub->dir < M_PI)
        cub->wall_hitx_in += TAILE_SIZE;
}
