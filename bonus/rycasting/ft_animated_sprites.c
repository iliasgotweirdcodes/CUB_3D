/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_animated_sprites.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ilel-hla <ilel-hla@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/12 21:58:21 by youmoumn          #+#    #+#             */
/*   Updated: 2025/10/28 02:47:46 by ilel-hla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

void	init_frames(t_sprites *anim)
{
	anim->frame_paths[0] = "textures/1bg.xpm";
	anim->frame_paths[1] = "textures/2bg.xpm";
	anim->frame_paths[2] = "textures/3bg.xpm";
	anim->frame_paths[3] = "textures/4bg.xpm";
}

void	load_sprite_frame(t_img *img, void *mlx_ptr, char *path, t_cub *cub)
{
	img->my_img = mlx_xpm_file_to_image(mlx_ptr, path,
			&img->width, &img->height);
	if (!img->my_img)
		ft_error(cub, NULL, "Failed to load sprite image\n", -1);
	img->my_img_addr = mlx_get_data_addr(img->my_img,
			&img->bpp, &img->line_len, &img->end);
	if (!img->my_img_addr)
		ft_error(cub, NULL, "Failed to get sprite image address\n", -1);
}

void	load_all_sprite_frames(t_sprites *anim, void *mlx_ptr, t_cub *cub)
{
	int	i;

	i = 0;
	while (i < 4)
	{
		load_sprite_frame(&anim->frames[i], mlx_ptr, anim->frame_paths[i], cub);
		i++;
	}
}

unsigned int	get_sprite_pixel(t_img *img, int x, int y)
{
	char	*dst;

	if (x < 0 || x >= img->width || y < 0 || y >= img->height)
		return (0);
	dst = img->my_img_addr + (y * img->line_len + x * (img->bpp / 8));
	return (*(unsigned int *)dst);
}

void	draw_animated_sprite(t_sprites *anim, t_img *img)
{
	int				frame_idx;
	int				frames_total;
	int				sx;
	int				sy;

	frames_total = TICKS_PER_FRAME * ANIM_FRAMES;
	anim->count++;
	if (anim->count >= frames_total)
		anim->count = 0;
	frame_idx = anim->count / TICKS_PER_FRAME;
	anim->x = (img->width / 8) - (anim->frames[frame_idx].width / 8);
	anim->y = (img->height / 8) - (anim->frames[frame_idx].height / 8);
	sy = 0;
	while (sy < anim->frames[frame_idx].height)
	{
		sx = 0;
		while (sx < anim->frames[frame_idx].width)
		{
			img->c = get_sprite_pixel(&anim->frames[frame_idx], sx, sy);
			if ((img->c & 0x00FFFFFF) != 0x000000)
				my_mlx_pixel_put(img, anim->x + sx, anim->y + sy, img->c);
			sx++;
		}
		sy++;
	}
}
