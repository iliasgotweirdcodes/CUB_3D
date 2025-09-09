/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_intersection.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youmoumn <youmoumn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/08 11:17:47 by youmoumn          #+#    #+#             */
/*   Updated: 2025/09/09 17:02:43 by youmoumn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

double ft_wall_dis(t_cub *cub)
{
    cub->distance = sqrt((cub->wall_x - cub->p_x) * (cub->wall_x - cub->p_x) + ((cub->wall_x + cub->p_y) * ((cub->wall_x + cub->p_y))));
    return (cub->distance);
}
// void ft_insec_h(t_cub *cub)
// {
// }
