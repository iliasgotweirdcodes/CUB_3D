/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_help_door_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youmoumn <youmoumn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/06 18:00:47 by youmoumn          #+#    #+#             */
/*   Updated: 2025/10/06 18:05:32 by youmoumn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

void	ft_init_door(t_cub *cub)
{
	cub->f_door_dis = 0;
	cub->h_door_dis = 0;
	cub->h_door_dis_x = 0;
	cub->h_door_dis_y = 0;
	cub->v_door_dis_x = 0;
	cub->v_door_dis_y = 0;
	cub->v_door_dis = 0;
}

void	ft_door_dis(t_cub *cub)
{
	if (cub->h_door_dis > cub->v_door_dis)
		cub->f_door_dis = cub->v_door_dis;
	else
		cub->f_door_dis = cub->h_door_dis;
}
