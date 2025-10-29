/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   load_textures_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youmoumn <youmoumn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 19:46:49 by ilel-hla          #+#    #+#             */
/*   Updated: 2025/10/29 17:56:00 by youmoumn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

void	load_texture(t_img *img, void *mlx_ptr, char *path, t_cub *cub)
{
	img->my_img = mlx_xpm_file_to_image(mlx_ptr, path,
			&img->width, &img->height);
	if (!img->my_img)
		ft_error(cub, NULL, "Failed to load texture image\n", -1);
	img->my_img_addr = mlx_get_data_addr(img->my_img,
			&img->bpp, &img->line_len, &img->end);
	if (!img->my_img_addr)
		ft_error(cub, NULL, "Failed to get texture image address\n", -1);
}

void	load_all_textures(t_cub *cub)
{
	load_texture(&cub->tex_no, cub->mlx, cub->no_texture, cub);
	load_texture(&cub->tex_so, cub->mlx, cub->so_texture, cub);
	load_texture(&cub->tex_we, cub->mlx, cub->we_texture, cub);
	load_texture(&cub->tex_ea, cub->mlx, cub->ea_texture, cub);
	load_texture(&cub->tex_door, cub->mlx, cub->door_texture, cub);
}

double	get_wall_hit(t_ray *ray)
{
	if (ray->hit_vertical)
		return ((ray->wall_v_y / TILE_SIZE)
			- floor(ray->wall_v_y / TILE_SIZE));
	else
		return ((ray->wall_h_x / TILE_SIZE)
			- floor(ray->wall_h_x / TILE_SIZE));
}

t_img	*choose_wall_texture(t_cub *cub, t_ray *ray, int *tex_x)
{
	t_img	*wall_tex;
	double	wall_hit;

	wall_tex = 0;
	if (is_door(cub, ray))
		wall_tex = &cub->tex_door;
	else if (ray->hit_vertical)
	{
		if (ray->fac_lef)
			wall_tex = &cub->tex_we;
		else if (ray->fac_right)
			wall_tex = &cub->tex_ea;
	}
	else
	{
		if (ray->fac_up)
			wall_tex = &cub->tex_no;
		else if (ray->fac_down)
			wall_tex = &cub->tex_so;
	}
	wall_hit = get_wall_hit(ray);
	*tex_x = tex_help_n(wall_tex, wall_hit);
	return (wall_tex);
}

void	draw_textured_wall(t_cub *cub, t_img *img, t_ray *ray, int y)
{
	int		tex_x;
	int		tex_y;
	t_img	*wall_tex;

	wall_tex = choose_wall_texture(cub, ray, &tex_x);
	img->wall_start = (cub->height / 2) - (ray->wall_height / 2);
	img->wall_pixel_pos = y - img->wall_start;
	tex_y = (img->wall_pixel_pos * wall_tex->height) / ray->wall_height;
	if (tex_y < 0)
		tex_y = 0;
	if (tex_y >= wall_tex->height)
		tex_y = wall_tex->height - 1;
	img->pixel = wall_tex->my_img_addr
		+ (tex_y * wall_tex->line_len + tex_x * (wall_tex->bpp / 8));
	img->color = *(unsigned int *)img->pixel;
	my_mlx_pixel_put(img, ray->index, y, img->color);
}
