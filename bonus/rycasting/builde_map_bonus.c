/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builde_map_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youmoumn <youmoumn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 23:41:32 by youmoumn          #+#    #+#             */
/*   Updated: 2025/10/06 17:59:00 by youmoumn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

double	ft_to_rad(double dgr)
{
	return (dgr * (M_PI / 180));
}

void	serche_snwe(t_cub *cub)
{
	int	j;
	int	i;

	i = 0;
	while (cub->map && cub->map[i])
	{
		j = 0;
		while (cub->map[i][j])
		{
			if (cub->map[i][j] == 'N' || cub->map[i][j] == 'E' ||
				cub->map[i][j] == 'W' || cub->map[i][j] == 'S')
			{
				cub->fov = ft_to_rad(50);
				cub->p_x = j * TILE_SIZE + 16;
				cub->p_y = i * TILE_SIZE + 16;
				cub->trend = cub->map[i][j];
				cub->map[i][j] = '0';
			}
			j++;
		}
		i++;
	}
}

void	ft_init_all(t_ray *ray)
{
	ray->wall_h_x = INT_MAX;
	ray->wall_h_y = INT_MAX;
	ray->wall_v_x = INT_MAX;
	ray->wall_v_y = INT_MAX;
	ray->h_distance = INT_MAX;
	ray->v_distance = INT_MAX;
	ray->hit_vertical = false;
}

void	my_mlx_pixel_put(t_img *img, int x, int y, int color)
{
	char	*dst;

	if (x >= 0 && x < img->width && y >= 0 && y < img->height)
	{
		dst = img->my_img_addr + (y * img->line_len + x * (img->bpp / 8));
		*(unsigned int *)dst = color;
	}
}

void	ft_help_init_b(t_ray *ray, t_cub *cub)
{
	ft_init_all(ray);
	ft_init_facing(ray);
	ft_insec_v(cub, ray);
	ft_insec_h(cub, ray);
	ft_wall_v_dis(cub, ray);
	ft_wall_h_dis(cub, ray);
	ft_small_dis(ray);
	ft_draw_wall(cub, ray);
}
