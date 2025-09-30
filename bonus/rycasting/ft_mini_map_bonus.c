/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_mini_map_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youmoumn <youmoumn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 10:21:25 by youmoumn          #+#    #+#             */
/*   Updated: 2025/09/30 15:39:12 by youmoumn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

void	filexpm_to_image(t_cub *cub)
{
	int	x;
	int	y;

	x = MINI_TILE;
	y = MINI_TILE;
	cub->img = mlx_xpm_file_to_image(cub->mlx, "./textures/black.xpm", &x, &y);
	if (!cub->img)
		printf("ERROR\n");
	cub->img1 = mlx_xpm_file_to_image(cub->mlx, "./textures/white.xpm", &x, &y);
	if (!cub->img1)
		printf("ERROR1\n");
}

void	ft_init_minim(t_cub *cub)
{
	cub->start_x = (cub->p_x - 5) * TILE_SIZE;
	cub->end_x = (cub->p_x + 5) * TILE_SIZE;
	cub->start_y = (cub->p_y - 3) * TILE_SIZE;
	cub->end_y = (cub->p_y + 3) * TILE_SIZE;
}

int	applly_map(t_cub *cub, int x, int y)
{
	int	i;
	int	j;
	
	filexpm_to_image(cub);
	ft_init_minim(cub);
	i = cub->start_x;
	while (i <= cub->end_x)
	{
		j = cub->start_y;
		while (j <= cub->end_y)
		{
			if (cub->map[i][j] == '1')
			{
				mlx_put_image_to_window(cub->mlx, cub->win, cub->img, (j - cub->start_x) * MINI_TILE, (i - cub->start_y) * MINI_TILE);
			}
			else if (cub->map[i][j] == '0')
			{
				mlx_put_image_to_window(cub->mlx, cub->win, cub->img1, (j - cub->start_x) * MINI_TILE, (i - cub->start_y) * MINI_TILE);
			}
			else if (cub->map[i][j] == 'S' || cub->map[i][j] == 'E' || cub->map[i][j] == 'W' || cub->map[i][j] == 'N')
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
	return (0);
}
