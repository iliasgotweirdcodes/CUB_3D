/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builde_map.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ucfdev <ucfdev@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/21 11:32:11 by ucfdev            #+#    #+#             */
/*   Updated: 2025/08/25 00:09:35 by ucfdev           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

int serche_snwe(t_cub *cub)
{
	int j;
	int i;
	i = 0;
	while (cub->map[i])
	{
		j = 0;
		while (cub->map[i][j])
		{
			if (cub->map[i][j] == 'N' || cub->map[i][j] == 'E' ||
				cub->map[i][j] == 'W' || cub->map[i][j] == 'S')
			{
				cub->p_x = i;
				cub->p_y = j;
				cub->trend = cub->map[i][j];
				return (1);
			}
			j++;
		}
		i++;
	}
	return (0);
}

void find_player_pos(t_cub *cub)
{
	serche_snwe(cub);
	if (cub->trend == 'N')
	{
		cub->dir_x = 0;
		cub->dir_y = -1;
	}
	else if (cub->trend == 'S')
	{
		cub->dir_x = 0;
		cub->dir_y = +1;
	}
	else if (cub->trend == 'W')
	{
		cub->dir_x = -1;
		cub->dir_y = 0;
	}
	else if (cub->trend == 'E')
	{
		cub->dir_x = +1;
		cub->dir_y = 0;
	}
}
void filexpm_to_image(t_cub *cub)
{
	int x = 32;
	int y = 32;
	cub->img = mlx_xpm_file_to_image(cub->mlx, "white.xpm", &x, &y);
	cub->img1 = mlx_xpm_file_to_image(cub->mlx, "black.xpm", &x, &y);
}
void player_moving(t_cub *cub, int x, int y)
{
	serche_snwe(cub);
	int j;
	int i = 0;
	while (i < cub->hight)
	{
		j = 0;
		while (j < cub->weith)
		{
			if (cub->map[i][j] == 'N')
			{
				printf("[%d]\n", cub->p_y);
				printf("[%d]\n", cub->p_x);
				mlx_pixel_put(cub->mlx, cub->win, cub->p_x * y, cub->p_y++ * x, 0x0000FF00);
			}
			j++;
		}
		i++;
	}
}
int presse_key(int keycode, t_cub *cub)
{
	printf("x%d\n", cub->p_x);
	printf("y%d\n", cub->p_y);
	if (keycode == KEY_DOW)
	{
		player_moving(cub, 0, +5);
	}
	else if (keycode == KEY_LEF)
	{
		player_moving(cub, -5, 0);
	}
	else if (keycode == KEY_RIG)
	{
		player_moving(cub, +5, 0);
	}
	else if (keycode == KEY_UP)
	{
		player_moving(cub, -5, 0);
	}
	return (0);
}
void applly_map(t_cub *cub)
{
	int i = 0;
	int j;
	filexpm_to_image(cub);
	serche_snwe(cub);
	while (i < cub->hight)
	{
		j = 0;
		while (j < cub->weith)
		{
			if (cub->map[i][j] == '1')
			{
				mlx_put_image_to_window(cub->mlx, cub->win, cub->img1, j * 32, i * 32);
			}
			else if (cub->map[i][j] == '0')
			{
				mlx_put_image_to_window(cub->mlx, cub->win, cub->img, j * 32, i * 32);
			}
			j++;
		}
		i++;
	}
}