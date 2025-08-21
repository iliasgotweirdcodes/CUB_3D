/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ucfdev <ucfdev@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/18 12:17:05 by ucfdev            #+#    #+#             */
/*   Updated: 2025/08/21 12:01:56 by ucfdev           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB_H
#define CUB_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "minilibx-linux/mlx.h"
#include "getnextline/get_next_line.h"
#include <fcntl.h>

#define KEY_EXIT 17


typedef struct s_cub
{
    void    *mlx;
    void    *win;
    char    **map;
    int     hight;
    int     weith;
    int     p_x;
    int     p_y;
	void	*img;
}   t_cub;

char	*get_next_line(int fd);
char    **red_map(char *file);
int	    len_x(char *map);
int	    len_y(char **map);
void	applly_map(t_cub * cub);

#endif