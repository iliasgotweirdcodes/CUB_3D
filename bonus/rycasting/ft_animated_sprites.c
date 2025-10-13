/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_animated_sprites.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youmoumn <youmoumn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/12 21:58:21 by youmoumn          #+#    #+#             */
/*   Updated: 2025/10/13 13:37:01 by youmoumn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

void apply_animation(t_sprites *anim, t_cub *cub)
{
    int x, y;
    
    x = 0; y = 0;
    if (anim->frames[0])
        anim->frames[0] = mlx_xpm_file_to_image(cub->mlx, "./textures/1bg.xpm", &x, &y);
    if (anim->frames[1])
        anim->frames[1] = mlx_xpm_file_to_image(cub->mlx, "./textures/2bg.xpm", &x, &y);
    if (anim->frames[2])
        anim->frames[2] = mlx_xpm_file_to_image(cub->mlx, "./textures/3bg.xpm", &x, &y);
    anim->count = 0;
    anim->x = 0;
    anim->y = 0;
}
void ft_animated_sprites(t_sprites *anim, t_cub *cub)
{
    // printf("LLLL\n");
    static int frame_counter = 0;

    if (frame_counter % 25 == 0)
        anim->count = (anim->count + 1) % 3;
    mlx_put_image_to_window(cub->mlx, cub->win, anim->frames[anim->count], anim->x, anim->y);
    frame_counter++;
}
