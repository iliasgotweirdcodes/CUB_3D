/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youmoumn <youmoumn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 23:41:37 by youmoumn          #+#    #+#             */
/*   Updated: 2025/09/16 17:11:42 by youmoumn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "cub.h"
int press_x(t_cub *cub)
{
    mlx_destroy_window(cub->mlx, cub->win);
    exit(0);
}
int clear_win(t_cub *cub) 
{
    mlx_clear_window(cub->mlx, cub->win);
    return (1);
}
void ft_init_all(t_ray *ray)
{
    ray->wall_Hhitx_in = 0;
    ray->wall_Hhity_in = 0;
    ray->wall_H_x = 0;
    ray->wall_H_y = 0;
    ray->wall_V_x = 0;
    ray->wall_V_y = 0;
    // cub->face_ang = 0;
}

int main_draw(t_cub *cub)
{
    t_ray *ray;
    ray = malloc(sizeof(t_ray));
    if (!ray)
        return (0);
    ray->dir = cub->dir - (cub->fov / 2);
    ray->index = 0;
    while (ray->index < cub->width)
    {
        ft_init_all(ray);
        ft_init_facing(cub ,ray);
        ft_insec_v(cub, ray);
        ft_insec_h(cub, ray);
        ft_wall_H_dis(cub, ray);
        ft_wall_V_dis(cub, ray);
        ft_small_dis(ray);
        ft_draw_wall(cub, ray);
        if (ray->wall_height >  cub->height)
            ray->wall_height =  cub->height;
        int start = (( cub->height) / 2 ) - (ray->wall_height / 2);
        while (start < (int)ray->wall_height + (( cub->height) / 2 ) - (ray->wall_height / 2))
        {
            mlx_pixel_put(cub->mlx, cub->win, ray->index , start, 0x00FFFFFF);
            start++;
        }
        ray->dir += (cub->fov / cub->width);
        ray->index++;
    }
    mlx_clear_window(cub->mlx, cub->win);
    return (0);
}
int main(int ac, char **av)
{
    (void)ac;
    t_cub *cub;
    cub = malloc(sizeof(t_cub));
    if (!cub)
        return (1);
    if (!av[1])
    {
        return (free(cub), 1);
    }
    cub->map = red_map(av[1]);
    // cub->width = len_x(*cub->map);
    // cub->height = len_y(cub->map);
    cub->width = 1100;
    cub->height = 600;
    serche_snwe(cub);
    ft_set_dir(cub);
	ft_set_fov(cub);
    cub->mlx = mlx_init();
    cub->win = mlx_new_window(cub->mlx, cub->width, cub->height, "cub_3D");
    mlx_hook(cub->win, KEY_EXIT, 0, press_x, cub);
    mlx_hook(cub->win, 2, 1, presse_key, cub);
    mlx_loop_hook(cub->mlx, main_draw, cub);
    mlx_loop(cub->mlx);
}