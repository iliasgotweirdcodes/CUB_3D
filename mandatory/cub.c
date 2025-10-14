/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youmoumn <youmoumn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 23:41:37 by youmoumn          #+#    #+#             */
/*   Updated: 2025/10/14 17:06:27 by youmoumn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	ft_help_norm_draw(t_cub *cub, t_img *img, t_ray *ray)
{
	img->width = cub->width;
	img->height = cub->height;
	img->my_img = mlx_new_image(cub->mlx, cub->width, cub->height);
	if (!img->my_img)
		return (1);
	img->my_img_addr = mlx_get_data_addr(img->my_img, &img->bpp, \
	&img->line_len, &img->end);
	if (!img->my_img_addr)
		return (1);
	ray->index = 0;
	ray->dir = cub->dir - (cub->fov / 2);
	return (0);
}

void	ft_loop_draw(t_cub *cub, t_ray *ray, t_img *img)
{
	int		start;
	int		end_w;
	int		i;

	ft_help_norm_draw(cub, img, ray);
	while (ray->index < cub->width)
	{
		ft_help_init(ray, cub);
		start = ((cub->height) / 2) - (ray->wall_height / 2);
		if (start < 0)
			start = 0;
		end_w = ray->wall_height + ((cub->height) / 2) - (ray->wall_height / 2);
		if (end_w > cub->height)
			end_w = cub->height;
		i = 0;
		while (i < start)
			my_mlx_pixel_put(img, ray->index, i++, cub->ceiling_color);
		while (start < end_w)
			draw_textured_wall(cub, img, ray, start++);
		i = start;
		while (i < cub->height)
			my_mlx_pixel_put(img, ray->index, i++, cub->floor_color);
		ray->dir += (cub->fov / cub->width);
		ray->index++;
	}
}

int	main_draw(t_cub *cub)
{
	t_ray	*ray;
	t_img	*img;

	ray = malloc(sizeof(t_ray));
	img = malloc(sizeof(t_img));
	if (!ray || !img)
		return (0);
	ft_loop_draw(cub, ray, img);
	mlx_put_image_to_window(cub->mlx, cub->win, img->my_img, 0, 0);
	mlx_destroy_image(cub->mlx, img->my_img);
	presse_key(cub);
	free(ray);
	free(img);
	return (0);
}

void	ft_help_main_norm(t_cub *cub)
{
	serche_snwe(cub);
	ft_set_dir(cub);
	ft_init_key(cub);
	cub->width = 1200;
	cub->height = 600;
}

void	mlx_fun(t_cub *cub)
{
	mlx_loop_hook(cub->mlx, clear_win, cub);
	mlx_hook(cub->win, KEY_EXIT, 0, press_x, cub);
	mlx_hook(cub->win, 2, 1L << 0, key_pr, cub);
	mlx_hook(cub->win, 3, 1L << 1, key_re, cub);
	mlx_loop_hook(cub->mlx, main_draw, cub);
}

void	ft_help_intmain(t_cub *cub)
{
	load_all_textures(cub);
	mlx_fun(cub);
}

int	main(int ac, char **av)
{
	t_cub	cub;

	if (ac != 2)
		return (ft_putstr_fd("Usage: ./cub3D <mapfile.cub>\n", 2), 1);
	if (!parsing(av[1], &cub))
		return (1);
	cub.key = malloc(sizeof(t_key));
	if (!cub.key)
		return (1);
	ft_help_main_norm(&cub);
	cub.mlx = mlx_init();
	if (!cub.mlx)
	{
		free_cub(&cub);
		return (1);
	}
	cub.win = mlx_new_window(cub.mlx, cub.width, cub.height, "cub_3D");
	if (!cub.win)
	{
		free_cub(&cub);
		return (1);
	}
	ft_help_intmain(&cub);
	mlx_loop(cub.mlx);
	free(cub.mlx);
	free_cub(&cub);
}
