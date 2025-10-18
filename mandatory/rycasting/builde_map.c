/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builde_map.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youmoumn <youmoumn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 23:41:32 by youmoumn          #+#    #+#             */
/*   Updated: 2025/10/18 11:11:57 by youmoumn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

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
				cub->fov = ft_to_rad(60);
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

int	press_x(t_cub *cub)
{
	mlx_destroy_window(cub->mlx, cub->win);
	exit(0);
	return (0);
}

int	clear_win(t_cub *cub)
{
	mlx_clear_window(cub->mlx, cub->win);
	return (1);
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
