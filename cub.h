/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ucfdev <ucfdev@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/18 12:17:05 by ucfdev            #+#    #+#             */
/*   Updated: 2025/08/20 18:23:32 by ucfdev           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB_H
#define CUB_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "minilibx-linux/mlx.h"

#define KEY_EXIT 17

typedef struct s_player
{
    int x;
    int y;
    int hight;
    int weith;
    int p_x;
    int p_y;
}   t_player;

typedef struct s_cub
{
    void    *mlx;
    void    *win;
}   t_cub;

#endif