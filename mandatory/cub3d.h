/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youmoumn <youmoumn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/18 14:25:13 by youmoumn          #+#    #+#             */
/*   Updated: 2025/10/29 17:37:54 by youmoumn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include <stdio.h>
# include <string.h>
# include <stdlib.h>
# include <unistd.h>
# include <math.h>
# include "../minilibx-linux/mlx.h"
# include "gnl/get_next_line.h"
# include <fcntl.h>
# include <stdbool.h>
# include <limits.h>

# define KEY_EXIT 17
# define KEY_LEF 65361
# define KEY_RIG 65363
# define ESC 65307

# define KEY_W 119
# define KEY_A 97
# define KEY_S 115
# define KEY_D 100
# define TILE_SIZE 64

typedef struct s_ray
{
	double	wall_h_y;
	double	wall_h_x;
	double	wall_v_x;
	double	wall_v_y;
	double	wall_vhitx_in;
	double	wall_vhity_in;
	double	wall_hhity_in;
	double	wall_hhitx_in;
	double	wall_fx;
	double	wall_fy;
	double	v_distance;
	double	h_distance;
	bool	fac_up;
	bool	fac_down;
	bool	fac_lef;
	bool	fac_right;
	double	fdistance;
	bool	hit_vertical;
	int		wall_height;
	int		index;
	double	dir;
	double	step_x;
	double	step_y;
}	t_ray;

typedef struct s_img
{
	void	*my_img;
	char	*my_img_addr;
	int		bpp;
	int		end;
	int		line_len;
	int		width;
	int		height;
	char	*pixel;
	int		color;
	int		wall_start;
	int		wall_pixel_pos;
}	t_img;

typedef struct s_key
{
	int	a;
	int	d;
	int	w;
	int	s;
	int	left;
	int	right;
}	t_key;

typedef struct s_cub
{
	void	*mlx;
	void	*win;
	char	**map;
	int		map_height;
	int		map_width;
	char	*no_texture;
	char	*so_texture;
	char	*we_texture;
	char	*ea_texture;
	int		floor_color;
	int		ceiling_color;
	int		height;
	int		width;
	double	p_x;
	double	p_y;
	int		dir_y;
	int		dir_x;
	double	dir;
	char	trend;
	void	*img;
	void	*img1;
	double	fov;
	t_key	*key;
	t_img	tex_no;
	t_img	tex_so;
	t_img	tex_we;
	t_img	tex_ea;
}	t_cub;

void	serche_snwe(t_cub *cub);
int		presse_key(t_cub *cub);
void	ft_set_dir(t_cub *cub);
double	ft_to_rad(double dgr);
void	ft_wall_h_dis(t_cub *cub, t_ray *ray);
void	ft_wall_v_dis(t_cub *cub, t_ray *ray);
void	ft_insec_h(t_cub *cub, t_ray *ray);
void	ft_insec_v(t_cub *cub, t_ray *ray);
void	ft_init_facing(t_ray *ray);
void	ft_small_dis(t_ray *ray);
void	ft_draw_wall(t_cub *cub, t_ray *ray);
double	fix_ang(double angle);
int		key_re(int keycode, t_cub *cub);
int		key_pr(int keycode, t_cub *cub);
void	ft_init_key(t_cub *cub);
void	ft_move_x(t_cub *cub, double next_px, int edg);
void	ft_move_d(t_cub *cub, double next_px, double next_py, double new_dir);
void	ft_move_a(t_cub *cub, double next_px, double next_py, double new_dir);
void	ft_move_w(t_cub *cub, double next_px, double next_py, double new_dir);
void	ft_move_s(t_cub *cub, double next_px, double next_py, double new_dir);
void	ft_move_y(t_cub *cub, double next_py, int edg);
int		ft_help_press(t_cub *cub, double next_px, double next_py, int edg);
void	ft_help_inter_h(t_cub *cub, t_ray *ray, double nx_s_y, double nx_s_x);
void	ft_help_inter_v(t_cub *cub, t_ray *ray, double nx_s_y, double nx_s_x);
int		press_x(t_cub *cub);
int		clear_win(t_cub *cub);
void	ft_init_all(t_ray *ray);
void	my_mlx_pixel_put(t_img *img, int x, int y, int color);
void	ft_help_init(t_ray *ray, t_cub *cub);
int		ft_help_norme(t_cub *cub);
void	ft_help_main_norm(t_cub *cub);
void	mlx_fun(t_cub *cub);
void	ft_help_intmain(t_cub *cub);
int		main_draw(t_cub *cub);

///////parssing///////

char	*get_next_line(int fd);
int		ft_atoi(char *str);
int		ft_strncmp(char *s1, char *s2, size_t n);
void	ft_putstr_fd(char *s, int fd);
char	*ft_substr(char *s, unsigned int start, size_t len);
char	*ft_strtrim(char *s1, char *set);
char	**ft_split(char *s, char c);
void	free_split(char **split);
void	free_cub(t_cub *cub);
void	free_textures(t_cub *cub);
void	free_map_rows(char **map, int rows);
int		check_file_extension(char *filename);
char	get_cfg_type(char *line);
int		valid_comma_count(char *line);
int		check_config(t_cub *cub, char *line, int fd);
int		parse_texture(t_cub *cub, char *line, char *id, int fd);
int		parse_color(t_cub *cub, char *line, char id, int fd);
void	handle_cfg_line(t_cub *cub, char *line, int *count, int fd);
int		parse_cfg(t_cub *cub, int fd);
int		read_map(char *file, t_cub *cub);
int		check_valid_chars(t_cub *cub);
int		check_one_player(t_cub *cub);
int		check_surrounded_by_walls(t_cub *cub);
int		parse_map(t_cub *cub);
int		is_map_line(char *line);
int		map_height(char *file);
int		map_width(char *file);
void	ft_error(t_cub *cub, char *line, char *msg, int fd);
int		check_for_gaps(char *line);
int		validate_configs(t_cub *cub);
int		parsing(char *file, t_cub *cub);
void	load_all_textures(t_cub *cub);
void	draw_textured_wall(t_cub *cub, t_img *img, t_ray *ray, int start);

#endif