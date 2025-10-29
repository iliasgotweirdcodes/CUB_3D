/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_mini_map_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youmoumn <youmoumn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 10:21:25 by youmoumn          #+#    #+#             */
/*   Updated: 2025/10/29 18:19:34 by youmoumn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

void	ft_init_minim(t_cub *cub)
{
	cub->start_x = cub->p_x - cub->mini_m_w / 2;
	cub->start_y = cub->p_y - cub->mini_m_h / 2;
	cub->end_x = cub->p_x + cub->mini_m_w / 2;
	cub->end_y = cub->p_y + cub->mini_m_h / 2;
}

void	ft_set_player(t_img **img, t_cub *cub)
{
	my_mlx_pixel_put(*img, (cub->mini_m_w * MINI_TILE) / 2 - 1, \
	(cub->mini_m_h * MINI_TILE) / 2 - 1, 0xFF0000);
	my_mlx_pixel_put(*img, (cub->mini_m_w * MINI_TILE) / 2, \
	(cub->mini_m_h * MINI_TILE) / 2 - 1, 0xFF0000);
	my_mlx_pixel_put(*img, (cub->mini_m_w * MINI_TILE) / 2 + 1, \
	(cub->mini_m_h * MINI_TILE) / 2 - 1, 0xFF0000);
	my_mlx_pixel_put(*img, (cub->mini_m_w * MINI_TILE) / 2 - 1, \
	(cub->mini_m_h * MINI_TILE) / 2, 0xFF0000);
	my_mlx_pixel_put(*img, (cub->mini_m_w * MINI_TILE) / 2, \
	(cub->mini_m_h * MINI_TILE) / 2, 0xFF0000);
	my_mlx_pixel_put(*img, (cub->mini_m_w * MINI_TILE) / 2 + 1, \
	(cub->mini_m_h * MINI_TILE) / 2, 0xFF0000);
	my_mlx_pixel_put(*img, (cub->mini_m_w * MINI_TILE) / 2 - 1, \
	(cub->mini_m_h * MINI_TILE) / 2 + 1, 0xFF0000);
	my_mlx_pixel_put(*img, (cub->mini_m_w * MINI_TILE) / 2, \
	(cub->mini_m_h * MINI_TILE) / 2 + 1, 0xFF0000);
	my_mlx_pixel_put(*img, (cub->mini_m_w * MINI_TILE) / 2 + 1, \
	(cub->mini_m_h * MINI_TILE) / 2 + 1, 0xFF0000);
}

void	ft_help_norm2(t_cub *cub, t_img **img, int i, int j)
{
	int	x;
	int	y;

	x = floor(j / TILE_SIZE);
	y = floor(i / TILE_SIZE);
	if (x < 0 || x > cub->map_width - 1 \
	|| y < 0 || y > cub->map_height - 1)
	{
		x = 0;
		y = 0;
	}
	if (x < 0 || x > (cub->map_width / TILE_SIZE) || \
	y < 0 || y > (cub->map_height / TILE_SIZE) || cub->map[y][x] == '1')
		my_mlx_pixel_put(*img, (j - cub->start_x) * MINI_TILE, \
		(i - cub->start_y) * MINI_TILE, 0x000000);
	if (cub->map[y][x] == '0')
		my_mlx_pixel_put(*img, (j - cub->start_x) * MINI_TILE, \
		(i - cub->start_y) * MINI_TILE, 0xFFFFFF);
	if (cub->map[y][x] == 'D')
        my_mlx_pixel_put(*img, (j - cub->start_x) * MINI_TILE, \
        (i - cub->start_y) * MINI_TILE, 0xFF);
}

int	applly_map(t_cub *cub, t_img **img)
{
	int	i;
	int	j;

	ft_init_minim(cub);
	i = cub->start_y;
	while (i <= cub->end_y)
	{
		j = cub->start_x;
		while (j <= cub->end_x)
		{
			ft_help_norm2(cub, img, i, j);
			j++;
		}
		i++;
	}
	ft_set_player(img, cub);
	return (0);
}
