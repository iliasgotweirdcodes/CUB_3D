/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builde_map.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ucfdev <ucfdev@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/21 11:32:11 by ucfdev            #+#    #+#             */
/*   Updated: 2025/08/25 23:50:22 by ucfdev           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

void serche_snwe(t_cub *cub)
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
				// cub->trend = cub->map[i][j];
				// cub->map[i][j] = '0';
				// return;
			}
			j++;
		}
		i++;
	}
}

void filexpm_to_image(t_cub *cub)
{
	int x = 32;
	int y = 32;
	cub->img = mlx_xpm_file_to_image(cub->mlx, "white.xpm", &x, &y);
	cub->img1 = mlx_xpm_file_to_image(cub->mlx, "black.xpm", &x, &y);
}

int presse_key(int keycode, t_cub *cub)
{
	printf("&%d&\n", cub->p_x);
	printf("&%d&\n", cub->p_y);
	printf("----%d\n", keycode);
	if (keycode == ESC)
	{
		mlx_destroy_window(cub->mlx, cub->win);
		exit(0);
	}
	else if (keycode == KEY_DOW)
	{
		cub->p_y++;
	}
	else if (keycode == KEY_LEF)
	{
		cub->p_x--;
	}
	else if (keycode == KEY_RIG)
	{
		cub->p_x++;
	}
	else if (keycode == KEY_UP)
	{
		cub->p_y--;
	}
	applly_map(cub, cub->p_x, cub->p_y);
	return (0);
}
void applly_map(t_cub *cub, int x, int y)
{
	int i = 0;
	int j;
	filexpm_to_image(cub);
	while (cub->map[i])
	{
		j = 0;
		while (cub->map[i][j])
		{
			if (cub->map[i][j] == '1')
			{
				mlx_put_image_to_window(cub->mlx, cub->win, cub->img, j * 32, i * 32);
			}
			else if (cub->map[i][j] == '0')
			{
				mlx_put_image_to_window(cub->mlx, cub->win, cub->img1, j * 32, i * 32);
			}
			else if (cub->map[i][j] == 'N')
			{
				printf("KKKKKK\n");
				mlx_pixel_put(cub->mlx, cub->win, x + 16 - 1, y + 16 - 1, 0x0000FF00);
				mlx_pixel_put(cub->mlx, cub->win, x + 16, y + 16 - 1, 0x0000FF00);
				mlx_pixel_put(cub->mlx, cub->win, x + 16 + 1, y + 16 - 1, 0x0000FF00);
				//
				mlx_pixel_put(cub->mlx, cub->win, x + 16 - 1, y + 16, 0x0000FF00);
				mlx_pixel_put(cub->mlx, cub->win, x + 16, y + 16, 0x0000FF00);
				mlx_pixel_put(cub->mlx, cub->win, x + 16 + 1, y + 16, 0x0000FF00);
				//
				mlx_pixel_put(cub->mlx, cub->win, x + 16 - 1, y + 16 + 1, 0x0000FF00);
				mlx_pixel_put(cub->mlx, cub->win, x + 16, y + 16 + 1, 0x0000FF00);
				mlx_pixel_put(cub->mlx, cub->win, x + 16 + 1, y + 16 + 1, 0x0000FF00);
			}
			j++;
		}
		i++;
	}
}
// void player_moving(t_cub *cub, int x, int y)
// {
// 	serche_snwe(cub);
// 	int j;
// 	int i = 0;
// 	while (i < cub->hight)
// 	{
// 		j = 0;
// 		while (j < cub->weith)
// 		{
// 			if (cub->map[i][j] == 'N')
// 			{
// 				printf("[%d]\n", cub->p_y);
// 				printf("[%d]\n", cub->p_x);
// 				mlx_pixel_put(cub->mlx, cub->win, x, y, 0x0000FF00);
// 			}
// 			j++;
// 		}
// 		i++;
// 	}
// }

// void move_player(t_cub *cub, int x, int y)
// {
// 	int i = 0;
// 	int j;
// 	while (cub->map[i])
// 	{
// 		j = 0;
// 		while (cub->map[i][j])
// 		{
// 			if (cub->map[i][j] == 'N')
// 			{
// 				mlx_pixel_put(cub->mlx, cub->win, y * 32 + 16, x * 32 + 16, 0x0000FF00);
// 			}
// 			j++;
// 		}
// 		i++;
// 	}
// }
// void find_player_pos(t_cub *cub)
// {
// 	serche_snwe(cub);
// 	if (cub->trend == 'N')
// 	{
// 		cub->dir_x = 0;
// 		cub->dir_y = -1;
// 	}
// 	else if (cub->trend == 'S')
// 	{
// 		cub->dir_x = 0;
// 		cub->dir_y = +1;
// 	}
// 	else if (cub->trend == 'W')
// 	{
// 		cub->dir_x = -1;
// 		cub->dir_y = 0;
// 	}
// 	else if (cub->trend == 'E')
// 	{
// 		cub->dir_x = +1;
// 		cub->dir_y = 0;
// 	}
// }