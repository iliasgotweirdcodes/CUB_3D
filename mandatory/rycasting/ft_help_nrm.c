/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_help_nrm.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youmoumn <youmoumn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/18 11:13:24 by youmoumn          #+#    #+#             */
/*   Updated: 2025/10/18 11:14:08 by youmoumn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

void	mlx_fun(t_cub *cub)
{
	mlx_loop_hook(cub->mlx, clear_win, cub);
	mlx_hook(cub->win, KEY_EXIT, 0, press_x, cub);
	mlx_hook(cub->win, 2, 1L << 0, key_pr, cub);
	mlx_hook(cub->win, 3, 1L << 1, key_re, cub);
	mlx_loop_hook(cub->mlx, main_draw, cub);
}

void	ft_help_intmain(t_cub *cub)
{
	load_all_textures(cub);
	mlx_fun(cub);
}
