/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   load_textures.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ilel-hla <ilel-hla@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/24 14:57:04 by ilel-hla          #+#    #+#             */
/*   Updated: 2025/09/24 17:56:08 by ilel-hla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

void	load_texture(t_img *img, void *mlx_ptr, char *path, t_cub *cub)
{
	img->my_img = mlx_xpm_file_to_image(mlx_ptr, path, &img->width, &img->height);
	if (!img->my_img)
		ft_error(cub, NULL, "Failed to load texture image\n", -1);
	img->my_img_addr = mlx_get_data_addr(img->my_img, &img->bpp, &img->line_len, &img->end);
	if (!img->my_img_addr)
		ft_error(cub, NULL, "Failed to get texture image address\n", -1);
}

void	load_all_textures(t_cub *cub)
{
	load_texture(&cub->tex_no, cub->mlx, cub->no_texture, cub);
	load_texture(&cub->tex_so, cub->mlx, cub->so_texture, cub);
	load_texture(&cub->tex_we, cub->mlx, cub->we_texture, cub);
	load_texture(&cub->tex_ea, cub->mlx, cub->ea_texture, cub);
}

// Helper function: choose texture and tex_x coordinate
t_img	*choose_wall_texture_and_tex_x(t_cub *cub, t_ray *ray, int *tex_x)
{
	t_img	*wall_tex;
	double	wall_hit;

	wall_tex = 0;
	wall_hit = 0.0;
	if (ray->hit_vertical)
	{
		if (ray->fac_lef)
			wall_tex = &cub->tex_we;
		if (ray->fac_right)
			wall_tex = &cub->tex_ea;
		wall_hit = ray->wall_V_y;
	}
	else
	{
		if (ray->fac_up)
			wall_tex = &cub->tex_no;
		if (ray->fac_down)
			wall_tex = &cub->tex_so;
		wall_hit = ray->wall_H_x;
	}
	wall_hit = wall_hit - floor(wall_hit);
	*tex_x = (int)(wall_hit * wall_tex->width);
	if ((ray->hit_vertical && ray->fac_right) || (!ray->hit_vertical && ray->fac_up))
		*tex_x = wall_tex->width - *tex_x - 1;
	return (wall_tex);
}

void	draw_textured_wall_stripe(t_cub *cub, t_img *img, t_ray *ray, int y)
{
	int		tex_x;
	int		tex_y;
	int		d;
	t_img	*wall_tex;
	char	*pixel;
	int		color;

	wall_tex = choose_wall_texture_and_tex_x(cub, ray, &tex_x);
	d = y * 256 - cub->height * 128 + ray->wall_height * 128;
	tex_y = ((d * wall_tex->height) / ray->wall_height) / 256;
	if (tex_y < 0)
		tex_y = 0;
	if (tex_y >= wall_tex->height)
		tex_y = wall_tex->height - 1;
	pixel = wall_tex->my_img_addr + (tex_y * wall_tex->line_len + tex_x * (wall_tex->bpp / 8));
	color = *(unsigned int *)pixel;
	my_mlx_pixel_put(img, ray->index, y, color);
}
