/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_intersection_bonus.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youmoumn <youmoumn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/08 11:17:47 by youmoumn          #+#    #+#             */
/*   Updated: 2025/09/27 18:18:15 by youmoumn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

double	fix_ang(double angle)
{
	angle = fmod(angle, 2 * M_PI);
	if (angle < 0)
		angle = (2 * M_PI) + angle;
	return (angle);
}

void	ft_init_facing(t_ray *ray)
{
	double	fix_angle;

	fix_angle = fix_ang(ray->dir);
	ray->fac_down = false;
	ray->fac_up = false;
	ray->fac_lef = false;
	ray->fac_right = false;
	ray->h_distance = INT_MAX;
	ray->v_distance = INT_MAX;
	ray->wall_hhitx_in = 0;
	ray->wall_hhity_in = 0;
	ray->wall_vhitx_in = 0;
	ray->wall_vhity_in = 0;
	if (fix_angle > 0 && fix_angle < M_PI)
		ray->fac_down = true;
	ray->fac_up = !ray->fac_down;
	if ((fix_angle < 0.5 * M_PI) || (fix_angle > 1.5 * M_PI))
		ray->fac_right = true;
	ray->fac_lef = !ray->fac_right;
}

void	ft_insec_h(t_cub *cub, t_ray *ray)
{
	double	step_x;
	double	step_y;
	double	next_step_x;
	double	next_step_y;

	ray->wall_hhity_in = floorl(cub->p_y / TILE_SIZE) * TILE_SIZE;
	if (ray->fac_down)
		ray->wall_hhity_in += TILE_SIZE;
	ray->wall_hhitx_in = cub->p_x + \
	(ray->wall_hhity_in - cub->p_y) / tan(ray->dir);
	step_y = TILE_SIZE;
	if (ray->fac_up)
		step_y *= -1;
	step_x = TILE_SIZE / tan(ray->dir);
	if (ray->fac_lef && step_x > 0)
		step_x *= -1;
	if (ray->fac_right && step_x < 0)
		step_x *= -1;
	next_step_x = ray->wall_hhitx_in;
	next_step_y = ray->wall_hhity_in;
	if (ray->fac_up)
		next_step_y -= 1;
	while (next_step_x >= 0 && next_step_x < cub->map_width * TILE_SIZE && \
		next_step_y >= 0 && next_step_y < cub->map_height * TILE_SIZE)
	{
		if (cub->map && cub->map[(int)(next_step_y / TILE_SIZE)] \
		[(int)(next_step_x / TILE_SIZE)] == '1')
		{
			ray->wall_h_x = next_step_x;
			if (ray->fac_up)
				ray->wall_h_y = next_step_y + 1;
			else
				ray->wall_h_y = next_step_y;
			break ;
		}
		next_step_x += step_x;
		next_step_y += step_y;
	}
}

void	ft_insec_v(t_cub *cub, t_ray *ray)
{
	double	step_x;
	double	step_y;
	double	next_step_x;
	double	next_step_y;

	ray->wall_vhitx_in = floorl(cub->p_x / TILE_SIZE) * TILE_SIZE;
	if (ray->fac_right)
		ray->wall_vhitx_in += TILE_SIZE;
	ray->wall_vhity_in = cub->p_y + \
	(ray->wall_vhitx_in - cub->p_x) * tan(ray->dir);
	step_x = TILE_SIZE;
	if (ray->fac_lef)
		step_x *= -1;
	step_y = TILE_SIZE * tan(ray->dir);
	if (ray->fac_up && step_y > 0)
		step_y *= -1;
	if (ray->fac_down && step_y < 0)
		step_y *= -1;
	next_step_x = ray->wall_vhitx_in;
	next_step_y = ray->wall_vhity_in;
	if (ray->fac_lef)
		next_step_x -= 1;
	while (next_step_y >= 0 && next_step_y < cub->map_height * TILE_SIZE && \
		next_step_x >= 0 && next_step_x < cub->map_width * TILE_SIZE)
	{
		if (cub->map && cub->map[(int)(next_step_y / TILE_SIZE)] \
		[(int)(next_step_x / TILE_SIZE)] == '1')
		{
			if (ray->fac_lef)
				ray->wall_v_x = next_step_x + 1;
			else
				ray->wall_v_x = next_step_x;
			ray->wall_v_y = next_step_y;
			break ;
		}
		next_step_x += step_x;
		next_step_y += step_y;
	}
}

void	ft_draw_wall(t_cub *cub, t_ray *ray)
{
	double	ppp;
	double	help;

	help = (ray->fdistance * cos(ray->dir - cub->dir));
	ppp = (cub->width / 2) / tan(cub->fov / 2);
	ray->wall_height = ((TILE_SIZE / help) * ppp);
}
