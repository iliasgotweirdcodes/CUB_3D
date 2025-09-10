/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youmoumn <youmoumn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 23:41:37 by youmoumn          #+#    #+#             */
/*   Updated: 2025/09/10 16:57:22 by youmoumn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "cub.h"
int press_x(t_cub *cub)
{
    mlx_destroy_window(cub->mlx, cub->win);
    exit(0);
}
// int clear(t_cub *cub) {
//     mlx_clear_window(cub->mlx, cub->win);
//     applly_map(cub, 0, 0);
//     return 1;
// }
int main(int ac, char **av)
{
    (void)ac;
    t_cub *cub;
    cub = malloc(sizeof(t_cub));
    if (!cub)
        return (1);
    if (!av[1])
    {
        return (free(cub), 1);
    }
    cub->map = red_map(av[1]);
    cub->width = len_x(*cub->map);
    cub->height = len_y(cub->map);
    serche_snwe(cub);
    ft_set_dir(cub);
	ft_set_fov(cub);
    ft_wall_dis(cub);
    // printf("{%f}\n", cub->distance);
    ft_insec_h(cub);
    cub->mlx = mlx_init();
    cub->win = mlx_new_window(cub->mlx, cub->width * TILE_SIZE, cub->height * TILE_SIZE, "cub_3D");
    applly_map(cub, cub->p_x, cub->p_y);
    mlx_hook(cub->win, KEY_EXIT, 0, press_x, cub);
    mlx_hook(cub->win, 2, 1, presse_key, cub);
    mlx_loop(cub->mlx);
}