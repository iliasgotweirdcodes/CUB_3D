/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_mouvment.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youmoumn <youmoumn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/02 14:42:51 by youmoumn          #+#    #+#             */
/*   Updated: 2025/09/19 22:15:53 by youmoumn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

// void ft_init_key(t_key *key)
// {
// 	key->s = 0;
// 	key->a = 0;
// 	key->d = 0;
// 	key->w = 0;
// 	key->left = 0;
// 	key->right = 0;
// }

int key_re(int keycode, t_key *key)
{
	if(keycode == KEY_S)
		key->s = 0;
	if(keycode == KEY_D)
		key->d = 0;
	if(keycode == KEY_A)
		key->a = 0;
	if(keycode == KEY_W)
		key->w = 0;
	if(keycode == KEY_LEF)
		key->left = 0;
	if(keycode == KEY_RIG)
		key->right = 0;
	return (0);
}
int key_pr(int keycode, t_key *key)
{
	if(keycode == KEY_S)
		key->s = 1;
	if(keycode == KEY_D)
		key->d = -1;
	if(keycode == KEY_A)
		key->a = 1;
	if(keycode == KEY_W)
		key->w = 1;
	if(keycode == KEY_LEF)
		key->left = 1;
	if(keycode == KEY_RIG)
		key->right = 1;
	return (0);
}


int presse_key(int keycode, t_cub *cub)
{
	double next_px;
	double next_py;
	double new_dir;
	double speed = 8;
	new_dir = fix_ang(cub->dir);
	// printf("......\n");
	if (keycode == ESC)
	{
		mlx_destroy_window(cub->mlx, cub->win);
		exit(0);
	}
	if (keycode == KEY_S)
	{
		next_px = cub->p_x - cos(new_dir) * speed;
		next_py = cub->p_y - sin(new_dir) * speed;
		if (cub->map[(int)(next_py) / TILE_SIZE][(int)(next_px) / TILE_SIZE] != '1')
		{
			cub->p_x = next_px;
			cub->p_y = next_py;
		}
	}
	if (keycode == KEY_W)
	{
		next_px = cub->p_x + cos(new_dir) * speed;
		next_py = cub->p_y + sin(new_dir) * speed;
		if (cub->map[(int)(next_py) / TILE_SIZE][(int)(next_px) / TILE_SIZE] != '1')
		{
			cub->p_x = next_px;
			cub->p_y = next_py;
		}
	}
	if (keycode == KEY_A)
	{
		next_px = cub->p_x + sin(new_dir) * speed;
		next_py = cub->p_y - cos(new_dir) * speed;
		if (cub->map[(int)(next_py) / TILE_SIZE][(int)(next_px) / TILE_SIZE] != '1')
		{
			cub->p_x = next_px;
			cub->p_y = next_py;
		}
	}
	if (keycode == KEY_D)
	{
		next_px = cub->p_x - sin(new_dir) * speed;
		next_py = cub->p_y + cos(new_dir) * speed;
		if (cub->map[(int)(next_py) / TILE_SIZE][(int)(next_px) / TILE_SIZE] != '1')
		{
			cub->p_x = next_px;
			cub->p_y = next_py;
		}
	}
	if (keycode == KEY_LEF)
	{
		cub->dir -= ft_to_rad(2);
	}
	if (keycode == KEY_RIG)
	{
		cub->dir += ft_to_rad(2);
	}
	return (0);
}
