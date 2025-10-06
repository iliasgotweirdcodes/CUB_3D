/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_help_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youmoumn <youmoumn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/14 15:51:55 by youmoumn          #+#    #+#             */
/*   Updated: 2025/10/06 18:06:18 by youmoumn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

void	ft_wall_h_dis(t_cub *cub, t_ray *ray)
{
	ray->h_distance = sqrt(pow((ray->wall_h_x - cub->p_x), 2) \
	+ pow((cub->p_y - ray->wall_h_y), 2));
	cub->h_door_dis = sqrt(pow((cub->h_door_dis_x - cub->p_x), 2) \
	+ pow((cub->p_y - cub->h_door_dis_y), 2));
}

void	ft_wall_v_dis(t_cub *cub, t_ray *ray)
{
	ray->v_distance = sqrt(pow((ray->wall_v_x - cub->p_x), 2) \
	+ pow((cub->p_y - ray->wall_v_y), 2));
	cub->v_door_dis = sqrt(pow((cub->v_door_dis_x - cub->p_x), 2) \
	+ pow((cub->p_y - cub->v_door_dis_y), 2));
}

void	ft_small_dis(t_ray *ray)
{
	if (ray->h_distance > ray->v_distance)
	{
		ray->fdistance = ray->v_distance;
		ray->wall_fx = ray->wall_v_x;
		ray->wall_fy = ray->wall_v_y;
		ray->hit_vertical = true;
	}
	else
	{
		ray->fdistance = ray->h_distance;
		ray->wall_fx = ray->wall_h_x;
		ray->wall_fy = ray->wall_h_y;
		ray->hit_vertical = false;
	}
}

void	ft_help_inter_h(t_cub *cub, t_ray *ray, double nx_s_y, double nx_s_x)
{
	while (nx_s_x >= 0 && nx_s_x < cub->map_width * TILE_SIZE && \
	nx_s_y >= 0 && nx_s_y < cub->map_height * TILE_SIZE)
	{
		if ((cub->map && cub->map[(int)(nx_s_y / TILE_SIZE)] \
		[(int)(nx_s_x / TILE_SIZE)] == '1') || \
		(cub->map && cub->map[(int)(nx_s_y / TILE_SIZE)] \
		[(int)(nx_s_x / TILE_SIZE)] == 'D'))
		{
			ray->wall_h_x = nx_s_x;
			if (ray->fac_up)
				ray->wall_h_y = nx_s_y + 1;
			else
				ray->wall_h_y = nx_s_y;
			ray->wall_h_x = nx_s_x;
			cub->h_door_dis_x = nx_s_x;
			cub->h_door_dis_y = nx_s_y;
			break ;
		}
		nx_s_x += ray->step_x;
		nx_s_y += ray->step_y;
	}
}

void	ft_help_inter_v(t_cub *cub, t_ray *ray, double nx_s_y, double nx_s_x)
{
	while (nx_s_y >= 0 && nx_s_y < cub->map_height * TILE_SIZE && \
	nx_s_x >= 0 && nx_s_x < cub->map_width * TILE_SIZE)
	{
		if ((cub->map && cub->map[(int)(nx_s_y / TILE_SIZE)] \
		[(int)(nx_s_x / TILE_SIZE)] == '1') || \
		(cub->map[(int)(nx_s_y / TILE_SIZE)] \
		[(int)(nx_s_x / TILE_SIZE)] == 'D'))
		{
			if (ray->fac_lef)
				ray->wall_v_x = nx_s_x + 1;
			else
				ray->wall_v_x = nx_s_x;
			ray->wall_v_y = nx_s_y;
			cub->v_door_dis_x = nx_s_x;
			cub->v_door_dis_y = nx_s_y;
			break ;
		}
		nx_s_x += ray->step_x;
		nx_s_y += ray->step_y;
	}
}
