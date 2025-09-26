/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_rot_mouse.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youmoumn <youmoumn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/26 11:55:40 by youmoumn          #+#    #+#             */
/*   Updated: 2025/09/26 13:05:22 by youmoumn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

int ft_move_mouse(t_cub *cub)
{
    int x;
    int x1 = cub->width;
    int y1 = cub->height;
    x = mlx_mouse_get_pos(cub->mlx, cub->win, &x1, &y1);
    cub->dir += ft_to_rad(2);
    main_draw(cub);
    printf("[%d]\n", x);
    return (0);
}