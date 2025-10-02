/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_mouvment.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youmoumn <youmoumn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/02 14:42:51 by youmoumn          #+#    #+#             */
/*   Updated: 2025/10/02 18:43:19 by youmoumn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

void	ft_init_key(t_cub *cub)
{
	cub->key->s = 0;
	cub->key->a = 0;
	cub->key->d = 0;
	cub->key->w = 0;
	cub->key->left = 0;
	cub->key->right = 0;
}

int	key_re(int keycode, t_cub *cub)
{
	if (keycode == KEY_S)
		cub->key->s = 0;
	if (keycode == KEY_D)
		cub->key->d = 0;
	if (keycode == KEY_A)
		cub->key->a = 0;
	if (keycode == KEY_W)
		cub->key->w = 0;
	if (keycode == KEY_LEF)
		cub->key->left = 0;
	if (keycode == KEY_RIG)
		cub->key->right = 0;
	return (0);
}

int	key_pr(int keycode, t_cub *cub)
{
	if (keycode == ESC)
	{
		mlx_destroy_window(cub->mlx, cub->win);
		exit(0);
	}
	if (keycode == KEY_S)
		cub->key->s = 1;
	if (keycode == KEY_D)
		cub->key->d = 1;
	if (keycode == KEY_A)
		cub->key->a = 1;
	if (keycode == KEY_W)
		cub->key->w = 1;
	if (keycode == KEY_LEF)
		cub->key->left = 1;
	if (keycode == KEY_RIG)
		cub->key->right = 1;
	return (0);
}
int ft_help_press(t_cub *cub, double x, double y)
{
	double	s_edg = 4;
	if (cub->map[(int)(x + s_edg) / TILE_SIZE][(int)(y + s_edg) / TILE_SIZE] != 1 && \
	cub->map[(int)(x - s_edg) / TILE_SIZE][(int)(y - s_edg) / TILE_SIZE] != 1)
	{
		return (1);
	}
	return (0);
}
int	presse_key(t_cub *cub)
{
	double	next_px;
	double	next_py;
	double	new_dir;
	double	speed = 5;
	double	s_edg = 4;

	new_dir = fix_ang(cub->dir);
	if (cub->key->s)
	{
		next_px = cub->p_x - cos(new_dir) * speed;
		next_py = cub->p_y - sin(new_dir) * speed;
		if (cub->map[(int)((cub->p_y + s_edg) / TILE_SIZE)][(int)((next_px + s_edg) / TILE_SIZE)] != '1' \
		&& cub->map[(int)((cub->p_y - s_edg) / TILE_SIZE)][(int)((next_px - s_edg) / TILE_SIZE)] != '1')
		{
			cub->p_x = next_px;
		}
		if (cub->map[(int)((next_py + s_edg) / TILE_SIZE)][(int)(cub->p_x / TILE_SIZE)] != '1' \
		&& cub->map[(int)((next_py - s_edg) / TILE_SIZE)][(int)((cub->p_x - s_edg) / TILE_SIZE)] != '1')
		{
			cub->p_y = next_py;
		}
	}
	if (cub->key->w)
	{
		next_px = cub->p_x + cos(new_dir) * speed;
		next_py = cub->p_y + sin(new_dir) * speed;
		if (cub->map[(int)((next_py - s_edg) / TILE_SIZE)][(int)((cub->p_x - s_edg) / TILE_SIZE)] != '1' \
		&& cub->map[(int)((next_py + s_edg) / TILE_SIZE)][(int)((cub->p_x + s_edg) / TILE_SIZE)] != '1')
		{
			cub->p_y = next_py;
		}
		if (cub->map[(int)((cub->p_y - s_edg) / TILE_SIZE)][(int)((next_px - s_edg) / TILE_SIZE)] != '1' \
		&& cub->map[(int)((cub->p_y + s_edg) / TILE_SIZE)][(int)((next_px + s_edg) / TILE_SIZE)] != '1')
		{
			cub->p_x = next_px;
		}
	}
	if (cub->key->a)
	{
		next_px = cub->p_x + sin(new_dir) * speed;
		next_py = cub->p_y - cos(new_dir) * speed;
		if (cub->map[(int)((cub->p_y + s_edg) / TILE_SIZE)][(int)((next_px + s_edg) / TILE_SIZE)] != '1' \
		&& cub->map[(int)((cub->p_y - s_edg) / TILE_SIZE)][(int)((next_px - s_edg) / TILE_SIZE)] != '1')
		{
			cub->p_x = next_px;
		}
		if (cub->map[(int)((next_py + s_edg) / TILE_SIZE)][(int)((cub->p_x + s_edg) / TILE_SIZE)] != '1' \
		&& cub->map[(int)((next_py - s_edg) / TILE_SIZE)][(int)((cub->p_x - s_edg) / TILE_SIZE)] != '1')
		{
			cub->p_y = next_py;
		}
	}
	if (cub->key->d)
	{
		next_px = cub->p_x - sin(new_dir) * speed;
		next_py = cub->p_y + cos(new_dir) * speed;
		if (cub->map[(int)((next_py - s_edg) / TILE_SIZE)][(int)((cub->p_x - s_edg) / TILE_SIZE)] != '1' \
		&& cub->map[(int)((next_py + s_edg) / TILE_SIZE)][(int)((cub->p_x + s_edg) / TILE_SIZE)] != '1')
		{
			cub->p_y = next_py;
		}
		if (cub->map[(int)((cub->p_y - s_edg) / TILE_SIZE)][(int)((next_px - s_edg) / TILE_SIZE)] != '1' \
		&& cub->map[(int)((cub->p_y + s_edg) / TILE_SIZE)][(int)((next_px + s_edg) / TILE_SIZE)] != '1')
		{
			cub->p_x = next_px;
		}
	}
	if (cub->key->left)
		cub->dir -= ft_to_rad(2);
	if (cub->key->right)
		cub->dir += ft_to_rad(2);
	return (0);
}
