/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ucfdev <ucfdev@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/18 12:16:50 by ucfdev            #+#    #+#             */
/*   Updated: 2025/08/25 19:20:06 by ucfdev           ###   ########.fr       */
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
    cub->weith = len_x(*cub->map);
    cub->hight = len_y(cub->map);
    serche_snwe(cub);
	// find_player_pos(cub);
    cub->mlx = mlx_init();
    cub->win = mlx_new_window(cub->mlx, cub->weith * 32, cub->hight * 32, "cub_3D");
    applly_map(cub, 0, 0);
    mlx_hook(cub->win, KEY_EXIT, 0, press_x, cub);
    mlx_hook(cub->win, 2, 1, presse_key, cub);
    mlx_loop(cub->mlx);
}