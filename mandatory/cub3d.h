/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youmoumn <youmoumn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/18 14:25:13 by youmoumn          #+#    #+#             */
/*   Updated: 2025/09/20 18:26:16 by youmoumn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */



#ifndef CUB3D_H
#define CUB3D_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>
#include "minilibx-linux/mlx.h"
// # include <mlx.h>
#include "gnl/get_next_line.h"
#include <fcntl.h>
#include <stdbool.h>
#include <limits.h>

// linux

#define KEY_EXIT 17
#define KEY_LEF 65361
#define KEY_RIG 65363
#define ESC 65307

#define KEY_W 119
#define KEY_A 97
#define KEY_S 115
#define KEY_D 100
# define TILE_SIZE 128
// # define MINI_TILE 0.8

// macos

// # define KEY_EXIT 17
// # define ESC     53
// # define KEY_LEF    123
// # define KEY_RIG   124
// # define KEY_W 13
// # define KEY_A 0
// # define KEY_S 1
// # define KEY_D 2

//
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

typedef struct s_img
{
	void *my_img;
	char *my_img_addr;
	int bpp;
	int end;
	int line_len;
}	t_img;


typedef struct s_key
{
    int a;
    int d;
    int w;
    int s;
    int left;
    int right;
}   t_key;

typedef struct s_cub
{
    void *mlx;
    void *win;
    char **map;
    int map_height;
    int map_width;
    char	*no_texture;
	char	*so_texture;
	char	*we_texture;
	char	*ea_texture;
	int		floor_color;
	int		ceiling_color;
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
    t_key *key;
    // struct s_key *key;
} t_cub;

void applly_map(t_cub *cub, int x, int y);
void serche_snwe(t_cub *cub);
// int presse_key(t_cub *cub);
int presse_key(t_cub *cub, t_key *key);
// void presse_key(t_cub *cub, t_key *key);
void ft_set_dir(t_cub *cub);
double  ft_to_rad(double dgr);
void    ft_set_line(t_cub *cub, double x_1, double y_1, int color);
void ft_wall_H_dis(t_cub *cub, t_ray *ray);
void ft_wall_V_dis(t_cub *cub, t_ray *ray);
void ft_insec_h(t_cub *cub, t_ray *ray);
void    ft_insec_v(t_cub *cub, t_ray *ray);
void    ft_init_facing(t_ray *ray);
void    ft_small_dis(t_ray *ray);
void    ft_draw_wall(t_cub * cub, t_ray *ray);
double	fix_ang(double angle);
void ft_init_key(t_key *key);
int key_re(int keycode, t_key *key);
int key_pr(int keycode, t_key *key);
// int update_player(t_cub *cub);
void ft_init_key2(t_key *key);
void ft_init_key(t_key *key);
void ft_init_key3(t_key *key);

///////parssing///////

char    *get_next_line(int fd);
int	    ft_atoi(char *str);
int	    ft_strncmp(char *s1, char *s2, size_t n);
void	ft_putstr_fd(char *s, int fd);
char	*ft_substr(char *s, unsigned int start, size_t len);
char	*ft_strtrim(char *s1, char *set);
char	**ft_split(char *s, char c);
void	free_split(char **split);
void	free_cub(t_cub *cub);
void    free_textures(t_cub *cub);
void	free_map_rows(char **map, int rows);
int	    check_file_extension(char *filename);
int	    parse_cfg(t_cub *cub, int fd);
int	    read_map(char *file, t_cub *cub);
int	    check_valid_chars(t_cub *cub);
int	    check_one_player(t_cub *cub);
int	    check_surrounded_by_walls(t_cub *cub);
int     parse_map(t_cub *cub);
int	    is_map_line(char *line);
int	    map_height(char *file);
int	    map_width(char *file);
void	ft_error(t_cub *cub, char *line, char *msg, int fd);
void	print_map(t_cub *cub);
int	    check_for_gaps(char *line);
int	parsing(char *file, t_cub *cub);

#endif