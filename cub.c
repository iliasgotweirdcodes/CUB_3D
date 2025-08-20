/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ucfdev <ucfdev@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/18 12:16:50 by ucfdev            #+#    #+#             */
/*   Updated: 2025/08/20 18:25:06 by ucfdev           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"
int press_x(t_cub *cub)
{
    mlx_destroy_window(cub->mlx, cub->win);
    exit(0);
}
int main()
{
    t_cub *cub;
    cub = malloc(sizeof(t_cub));
    if (!cub)
    return (1);
    cub->mlx = mlx_init();
    cub->win = mlx_new_window(cub->mlx, 600 , 600 , "cub_3D");
    int i = 0;
    int j = 0;
    while (i < 1000)
    {
        while(j < i)
        {
            mlx_pixel_put(cub->mlx, cub->win, j , i, 0xFFFFFFFF);
            j++;
        }
        i++;
    }
    mlx_hook(cub->win, KEY_EXIT, 0, press_x, cub);
    mlx_loop(cub->mlx);
    printf("LLLLLLLLL\n");
}