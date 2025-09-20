/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_mouvment.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youmoumn <youmoumn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/02 14:42:51 by youmoumn          #+#    #+#             */
/*   Updated: 2025/09/20 18:26:09 by youmoumn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

void ft_init_key2(t_key *key)
{
	key->s = 0;
	key->a = 0;
	key->d = 0;
	key->w = 0;
	key->left = 0;
	key->right = 0;
}

void ft_init_key(t_key *key)
{
	printf("ARE=> [%d]\n", key->a);
    printf("DRE=> [%d]\n", key->d);
    printf("SRE=> [%d]\n", key->s);
    printf("WRE=> [%d]\n", key->w);
    printf("LRE=> [%d]\n", key->left);
    printf("RRE=> [%d]\n", key->right);
}
void ft_init_key3(t_key *key)
{
	printf("APR=> [%d]\n", key->a);
    printf("DPR=> [%d]\n", key->d);
    printf("SPR=> [%d]\n", key->s);
    printf("WPR=> [%d]\n", key->w);
    printf("LPR=> [%d]\n", key->left);
    printf("RPR=> [%d]\n", key->right);
}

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
	ft_init_key(key);
	return (0);
}
int key_pr(int keycode, t_key *key)
{
	if(keycode == KEY_S)
		key->s = 1;
	if(keycode == KEY_D)
		key->d = 1;
	if(keycode == KEY_A)
		key->a = 1;
	if(keycode == KEY_W)
		key->w = 1;
	if(keycode == KEY_LEF)
		key->left = 1;
	if(keycode == KEY_RIG)
		key->right = 1;
	ft_init_key3(key);
	return (0);
}


int presse_key(t_cub *cub, t_key *key)
{
	double next_px;
	double next_py;
	double new_dir;
	double speed = 8;
	new_dir = fix_ang(cub->dir);
	// t_key *key = malloc(sizeof(key));
	// if (!key)
		// return (1);
    ft_init_key2(key);
	if (key->s != 0)
	{
		printf("S=====>[%d]\n", key->s);
		next_px = cub->p_x - cos(new_dir) * speed;
		next_py = cub->p_y - sin(new_dir) * speed;
		if (cub->map[(int)(next_py) / TILE_SIZE][(int)(next_px) / TILE_SIZE] != '1')
		{
			cub->p_x = next_px;
			cub->p_y = next_py;
		}
	}
	if (key->w != 0)
	{
		printf("W=====>[%d]\n", key->w);
		next_px = cub->p_x + cos(new_dir) * speed;
		next_py = cub->p_y + sin(new_dir) * speed;
		if (cub->map[(int)(next_py) / TILE_SIZE][(int)(next_px) / TILE_SIZE] != '1')
		{
			cub->p_x = next_px;
			cub->p_y = next_py;
		}
	}
	if (key->a != 0)
	{
		printf("A=====>[%d]\n", key->a);
		next_px = cub->p_x + sin(new_dir) * speed;
		next_py = cub->p_y - cos(new_dir) * speed;
		if (cub->map[(int)(next_py) / TILE_SIZE][(int)(next_px) / TILE_SIZE] != '1')
		{
			cub->p_x = next_px;
			cub->p_y = next_py;
		}
	}
	if (key->d != 0)
	{
		printf("D=====>[%d]\n", key->d);
		next_px = cub->p_x - sin(new_dir) * speed;
		next_py = cub->p_y + cos(new_dir) * speed;
		if (cub->map[(int)(next_py) / TILE_SIZE][(int)(next_px) / TILE_SIZE] != '1')
		{
			cub->p_x = next_px;
			cub->p_y = next_py;
		}
	}
	if (key->left != 0)
	{
		printf("L=====>[%d]\n", key->left);
		new_dir -= ft_to_rad(2);
	}
	if (key->right != 0)
	{
		printf("R=====>[%d]\n", key->right);
		new_dir += ft_to_rad(2);
	}
	return (0);
}
