/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_mouvment_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youmoumn <youmoumn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/02 14:42:51 by youmoumn          #+#    #+#             */
/*   Updated: 2025/10/04 16:53:36 by youmoumn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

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

int	ft_help_press(t_cub *cub, double next_px, double next_py, int edg)
{
	int	x;
	int	y;
	int	x1;
	int	y1;

	x = (int)((next_px + edg) / TILE_SIZE);
	y = (int)((next_py + edg) / TILE_SIZE);
	x1 = (int)((next_px - edg) / TILE_SIZE);
	y1 = (int)((next_py - edg) / TILE_SIZE);
	if (cub->map[y][x] != '1' \
	&& cub->map[y1][x1] != '1' \
	&& cub->map[y1][x] != '1' && cub->map[y][x1] != '1')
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

	next_px = 0.0;
	next_py = 0.0;
	new_dir = fix_ang(cub->dir);
	ft_move_s(cub, next_px, next_py, new_dir);
	ft_move_w(cub, next_px, next_py, new_dir);
	ft_move_a(cub, next_px, next_py, new_dir);
	ft_move_d(cub, next_px, next_py, new_dir);
	if (cub->key->left)
		cub->dir -= ft_to_rad(2);
	if (cub->key->right)
		cub->dir += ft_to_rad(2);
	return (0);
}
