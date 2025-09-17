/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youmoumn <youmoumn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 19:18:02 by youmoumn          #+#    #+#             */
/*   Updated: 2025/09/17 15:37:19 by youmoumn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB_H
#define CUB_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>
#include "minilibx-linux/mlx.h"
// # include <mlx.h>
#include "getnextline/get_next_line.h"
#include <fcntl.h>
#include <stdbool.h>

// linux

#define KEY_EXIT 17
#define KEY_LEF 65361
#define KEY_RIG 65363
#define ESC 65307

#define KEY_W 119
#define KEY_A 97
#define KEY_S 115
#define KEY_D 100
#ifndef TILE_SIZE
# define TILE_SIZE 32
// # define MINI_TILE 8
#endif

// macos

//  # define KEY_EXIT 17
//  # define ESC     53
//  # define KEY_LEF    123
//  # define KEY_RIG   124

//  # define KEY_W 13
//  # define KEY_A 0
//  # define KEY_S 1
//  # define KEY_D 2
typedef struct s_ray
{
    double wall_H_y;
    double wall_H_x;
    double wall_V_x;
    double wall_V_y;
    double wall_Vhitx_in;
    double wall_Vhity_in;
    double wall_Hhity_in;
    double wall_Hhitx_in;
    double wall_FX;
    double wall_FY;
    // double wall_height;
    double  V_distance;
    double  H_distance;
    bool fac_up;
    bool fac_down;
    bool fac_lef;
    bool fac_right;
    double  Fdistance;
    bool hit_vertical;
    int wall_height;
    int index;
    double dir;
} t_ray;


typedef struct s_cub
{
    void *mlx;
    void *win;
    char **map;
    int height_map;
    int width_map;
    int height;
    int width;
    double p_x;
    double p_y;
    int dir_y;
    int dir_x;
    double dir;
    char trend;
    int face_ang;
    void *img;
    void *img1;
    double fov;
    int nb_ray;
    double ray_angle_step;
    int step;
    double start_angle;
	double angle_step;
} t_cub;

char *get_next_line(int fd);
char **red_map(char *file);
int len_x(char *map);
int len_y(char **map);
void applly_map(t_cub *cub, int x, int y, t_ray *ray);
void ft_set_fov(t_cub *cub);
void serche_snwe(t_cub *cub);
int presse_key(int keycode, t_cub *cub);
void ft_set_dir(t_cub *cub);
double  ft_to_rad(double dgr);
void    ft_set_line(t_cub *cub, double x_1, double y_1, int color);
void ft_wall_H_dis(t_cub *cub, t_ray *ray);
void ft_wall_V_dis(t_cub *cub, t_ray *ray);
void ft_insec_h(t_cub *cub, t_ray *ray);
void    ft_insec_v(t_cub *cub, t_ray *ray);
// void    ft_init_facing(t_ray *ray);
void    ft_init_facing(t_cub *cub, t_ray *ray);
void    ft_small_dis(t_ray *ray);
void    ft_draw_wall(t_cub * cub, t_ray *ray);
#endif