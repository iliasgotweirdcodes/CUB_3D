/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_mini_map_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youmoumn <youmoumn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 10:21:25 by youmoumn          #+#    #+#             */
/*   Updated: 2025/10/01 18:53:34 by youmoumn         ###   ########.fr       */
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
	cub->mini_m_h = cub->height / 5;
    cub->mini_m_w = cub->width / 5;
	cub->start_x = cub->p_x - (cub->mini_m_w / 2);
	if (cub->start_x < 0)
		cub->start_x = 0;
	cub->start_y = cub->p_y - (cub->mini_m_h / 2);
	if (cub->start_y < 0)
		cub->start_y = 0;
	cub->end_x = cub->p_x + (cub->mini_m_w / 2);
	if (cub->end_x >= cub->map_width)
		cub->end_x = cub->map_width - 1;
	cub->end_y = cub->p_y + (cub->mini_m_h / 2);
	if (cub->end_y >= cub->map_height)
		cub->end_y = cub->map_height - 1;
}
int	applly_map(t_cub *cub, int x, int y)
{
	int	i;
	int	j;
	(void)x;
	(void)y;
	
	filexpm_to_image(cub);
	ft_init_minim(cub);
	printf("[%d]\n", cub->start_x);
	printf("[%d]\n", cub->start_y);
	i = cub->start_y;
	while (i <= cub->end_y)
	{
		j = cub->start_x;
		while (j <= cub->end_x)
		{
			if (cub->map[i][j] == '0')
			{
				mlx_put_image_to_window(cub->mlx, cub->win, cub->img1, (j - cub->start_x) * MINI_TILE, (i - cub->start_y) * MINI_TILE);
			}
			if (cub->map[i][j] == '1')
			{
				mlx_put_image_to_window(cub->mlx, cub->win, cub->img, (j - cub->start_x) * MINI_TILE, (i - cub->start_y) * MINI_TILE);
			}
			else
			{
				mlx_pixel_put(cub->mlx, cub->win, cub->width / 5 * MINI_TILE, cub->height / 5 * MINI_TILE, 0x0000FF00);
			}
			j++;
		}
		i++;
	}
	return (0);
}
