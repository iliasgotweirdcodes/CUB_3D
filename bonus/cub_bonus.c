/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub_bonus.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youmoumn <youmoumn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 23:41:37 by youmoumn          #+#    #+#             */
/*   Updated: 2025/10/13 22:05:48 by youmoumn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

int	ft_help_draw_b(t_img *img, t_cub *cub, t_ray *ray)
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

void	ft_loop_draw_b(t_ray *ray, t_cub *cub, t_img *img)
{
	int		start;
	int		end_w;
	int		i;

	while (ray->index < cub->width)
	{
		ft_help_init_b(ray, cub);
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
	// t_sprites *anim;

	ray = malloc(sizeof(t_ray));
	img = malloc(sizeof(t_img));
	// anim = malloc(sizeof(t_sprites));
	if (!ray || !img)
		return (0);
	ft_help_draw_b(img, cub, ray);
	ft_loop_draw_b(ray, cub, img);
	applly_map(cub, &img);
	// apply_animation(anim, cub);
	// ft_animated_sprites(anim, cub);
	mlx_put_image_to_window(cub->mlx, cub->win, img->my_img, 0, 0);
	mlx_destroy_image(cub->mlx, img->my_img);
	presse_key(cub);
	free(ray);
	free(img);
	return (0);
}

void	ft_help_main_norm(t_cub *cub)
{
	load_all_textures(cub);
	cub->mini_m_h = cub->height / 4;
	cub->mini_m_w = cub->width / 4;
	mlx_loop_hook(cub->mlx, clear_win, cub);
	mlx_hook(cub->win, KEY_EXIT, 0, press_x, cub);
	mlx_hook(cub->win, 2, 1L << 0, key_pr, cub);
	mlx_hook(cub->win, 3, 1L << 1, key_re, cub);
	mlx_hook(cub->win, 6, 1L << 6, ft_move_mouse, cub);
	mlx_loop_hook(cub->mlx, main_draw, cub);
}

int	main(int ac, char **av)
{
	t_cub	cub;
	// t_sprites *anim;

	if (ac != 2)
	{
		return (ft_putstr_fd("Usage: ./cub3D_bonus <mapfile.cub>\n", 2), 1);
	}
	if (!parsing(av[1], &cub))
		return (1);
	cub.key = malloc(sizeof(t_key));
	// anim = malloc(sizeof(t_sprites));
	if (!cub.key)
		return (1);
	cub.width = 1200;
	cub.height = 600;
	serche_snwe(&cub);
	ft_set_dir(&cub);
	ft_init_key(&cub);
	cub.mlx = mlx_init();
	cub.win = mlx_new_window(cub.mlx, cub.width, cub.height, "cub_3D_bonus");
	// apply_animation(anim, &cub);
	// ft_animated_sprites(anim, &cub);
	ft_help_main_norm(&cub);
	mlx_loop(cub.mlx);
	free_cub(&cub);
	free(cub.key);
}
