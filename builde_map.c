/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builde_map.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ucfdev <ucfdev@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/21 11:32:11 by ucfdev            #+#    #+#             */
/*   Updated: 2025/08/21 13:29:05 by ucfdev           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

void filexpm_to_image(t_cub * cub)
{
	int x = 1000;
	int y = 1000;
	cub->img = mlx_xpm_file_to_image(cub->mlx,"b.xpm", &y, &x);
}

void	applly_map(t_cub * cub)
{
	int i = 0;
	int j;
	// printf("{%d}\n", cub->weith);
	// printf("{%d}\n", cub->hight);
	filexpm_to_image(cub);
	while(cub->map[i])
	{
		j = 0;
		while(cub->map[i][j])
		{
			if(cub->map[i][j] == '1')
			{
				mlx_put_image_to_window(cub->mlx, cub->win, cub->img, cub->weith, cub->hight);
			}
			j++;
		}
		i++;
	}
}