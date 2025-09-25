/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youmoumn <youmoumn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 23:41:37 by youmoumn          #+#    #+#             */
/*   Updated: 2025/09/25 14:02:05 by youmoumn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "cub3d.h"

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
    // ray->wall_Hhitx_in = 0;
    // ray->wall_Hhity_in = 0;
    ray->wall_H_x = INT_MAX;
    ray->wall_H_y = INT_MAX;
    ray->wall_V_x = INT_MAX;
    ray->wall_V_y = INT_MAX;
    ray->H_distance = INT_MAX;
    ray->V_distance = INT_MAX;
    ray->hit_vertical = false;
}
void    my_mlx_pixel_put(t_img *img , int x, int y, int color)
{
    char    *dst;
    
    if (x >= 0 && x < img->width && y >= 0 && y < img->height)
    {
        dst = img->my_img_addr + (y * img->line_len + x * (img->bpp / 8));
        *(unsigned int*)dst = color;
    }
}

int main_draw(t_cub *cub)
{
    t_ray *ray;
    t_img *img;
    int start;
    int end_w;
    int i;
    ray = malloc(sizeof(t_ray));
    img = malloc(sizeof(t_img));
    if (!ray || !img)
        return (0);
    
    img->width = cub->width;
    img->height = cub->height;
    img->my_img = mlx_new_image(cub->mlx, cub->width, cub->height);
    if (!img->my_img)
        return (1);
    img->my_img_addr = mlx_get_data_addr(img->my_img, &img->bpp, &img->line_len, &img->end);
    if (!img->my_img_addr)
        return (1);
    ray->index = 0;
    ray->dir = cub->dir - (cub->fov / 2);
    while (ray->index < cub->width)
    {
        ft_init_all(ray);
        ft_init_facing(ray);
        ft_insec_v(cub, ray);
        ft_insec_h(cub, ray);
        ft_wall_V_dis(cub, ray);
        ft_wall_H_dis(cub, ray);
        ft_small_dis(ray);
        ft_draw_wall(cub, ray);
        if (ray->wall_height >  cub->height)
            ray->wall_height =  cub->height;
        start = ((cub->height) / 2 ) - (ray->wall_height / 2);
        // if (start < 0)
        //     start = 0;
        end_w = ray->wall_height + ((cub->height) / 2 ) - (ray->wall_height / 2);
        // if (end_w > cub->height)
        //     end_w = cub->height;
        i = 0;
        while(i < start)
        {
            // mlx_pixel_put(cub->mlx, cub->win, ray->index , i, cub->ceiling_color);
            my_mlx_pixel_put(img, ray->index, i, cub->ceiling_color);
            i++;
        }
        while (start < end_w)
        {
            // my_mlx_pixel_put(img, ray->index, start, 0x00FFFFFF);
            // if (ray->hit_vertical)
            //     my_mlx_pixel_put(img, ray->index, start, 0x00FFFFFF);
            // else   
            //     my_mlx_pixel_put(img, ray->index, start, 0x00FF00FF);
            draw_textured_wall_stripe(cub, img, ray, start);
            start++;
        }
        i = start;
        while(i < cub->height)
        {
            // mlx_pixel_put(cub->mlx, cub->win, ray->index , i, cub->floor_color);
            my_mlx_pixel_put(img, ray->index, i, cub->floor_color);
            i++;
        }
        ray->dir += (cub->fov / cub->width);
        ray->index++;
    }
    mlx_put_image_to_window(cub->mlx, cub->win, img->my_img, 0, 0);
    mlx_destroy_image(cub->mlx, img->my_img);
    presse_key(cub);
    // free(ray);
    // free(img);
    return (0);
}


int press_esc(t_cub *cub)
{
	mlx_destroy_window(cub->mlx, cub->win);
	exit(0);
}

int main(int ac, char **av)
{
    t_cub cub;

    if (ac != 2)
    {
        return (ft_putstr_fd("Usage: ./cub3D <mapfile.cub>\n", 2), 1);
    }
	if (!parsing(av[1], &cub))
        return (1);
    cub.key = malloc(sizeof(t_key));
    if (!cub.key)
        return (1);
    cub.width = 1200;
    cub.height = 600;
    serche_snwe(&cub);
    ft_set_dir(&cub);
    ft_init_key(&cub);
    cub.mlx = mlx_init();
    cub.win = mlx_new_window(cub.mlx, cub.width, cub.height, "cub_3D");
     load_all_textures(&cub);
    mlx_loop_hook(cub.mlx, clear_win, &cub);
    mlx_hook(cub.win, KEY_EXIT, 0, press_x, &cub);
    mlx_hook(cub.win, 2, 1L<<0, key_pr, &cub);
    mlx_hook(cub.win, 3, 1L<<1, key_re, &cub);
    mlx_loop_hook(cub.mlx, main_draw, &cub);
    mlx_loop(cub.mlx);
    free_cub(&cub);
}
