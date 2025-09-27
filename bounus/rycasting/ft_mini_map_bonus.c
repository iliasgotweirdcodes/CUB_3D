/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_mini_map_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youmoumn <youmoumn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 10:21:25 by youmoumn          #+#    #+#             */
/*   Updated: 2025/09/27 17:33:02 by youmoumn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

void	ft_init_minim(t_cub *cub)
{
	cub->start_x = cub->p_x - 5;
	cub->end_x = cub->p_x + 5;
	cub->start_y = cub->p_y - 5;
	cub->end_y = cub->p_y + 5;
}

void	filexpm_to_image(t_cub *cub)
{
	int	x;
	int	y;

	x = (TILE_SIZE / MINI_TILE);
	y = (TILE_SIZE / MINI_TILE);
	cub->img = mlx_xpm_file_to_image(cub->mlx, "./texter/white.xpm", &x, &y);
	if (!cub->img)
		printf("ERROR\n");
	cub->img1 = mlx_xpm_file_to_image(cub->mlx, "./texter/black.xpm", &x, &y);
	if (!cub->img1)
		printf("ERROR1\n");
}

void	applly_map(t_cub *cub, int x, int y)
{
	int	i;
	int	j;

	filexpm_to_image(cub);
	i = 0;
	while (cub->map[i])
	{
		j = 0;
		while (cub->map[i][j])
		{
			if (cub->map[i][j] == '1')
			{
				mlx_put_image_to_window(cub->mlx, cub->win, cub->img, j * (TILE_SIZE / MINI_TILE), i * (TILE_SIZE / MINI_TILE));
			}
			else if (cub->map[i][j] == '0')
			{
				mlx_put_image_to_window(cub->mlx, cub->win, cub->img1, j * (TILE_SIZE / MINI_TILE), i * (TILE_SIZE / MINI_TILE));
			}
			else
			{
				mlx_pixel_put(cub->mlx, cub->win, x - 1, y - 1, 0x0000FF00);
				mlx_pixel_put(cub->mlx, cub->win, x, y - 1, 0x0000FF00);
				mlx_pixel_put(cub->mlx, cub->win, x + 1, y - 1, 0x0000FF00);
				mlx_pixel_put(cub->mlx, cub->win, x - 1, y, 0x0000FF00);
				mlx_pixel_put(cub->mlx, cub->win, x, y, 0x0000FF00);
				mlx_pixel_put(cub->mlx, cub->win, x + 1, y, 0x0000FF00);
				mlx_pixel_put(cub->mlx, cub->win, x - 1, y + 1, 0x0000FF00);
				mlx_pixel_put(cub->mlx, cub->win, x, y + 1, 0x0000FF00);
				mlx_pixel_put(cub->mlx, cub->win, x + 1, y + 1, 0x0000FF00);
			}
			j++;
		}
		i++;
	}
}
