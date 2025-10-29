/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youmoumn <youmoumn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/18 14:25:13 by youmoumn          #+#    #+#             */
/*   Updated: 2025/10/29 17:49:27 by youmoumn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_BONUS_H
# define CUB3D_BONUS_H

# include <stdio.h>
# include <string.h>
# include <stdlib.h>
# include <unistd.h>
# include <math.h>
# include "../minilibx-linux/mlx.h"
# include "gnl/get_next_line_bonus.h"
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
# define MINI_TILE 0.8

# define ANIM_FRAMES 4
# define TICKS_PER_FRAME 10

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
	void			*my_img;
	char			*my_img_addr;
	int				bpp;
	int				end;
	int				line_len;
	int				width;
	int				height;
	char			*pixel;
	int				color;
	unsigned int	c;
	int				wall_start;
	int				wall_pixel_pos;
}	t_img;

typedef struct s_sprites
{
	t_img	frames[4];
	char	*frame_paths[4];
	int		count;
	int		x;
	int		y;
}	t_sprites;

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
	void				*mlx;
	void				*win;
	char				**map;
	int					map_height;
	int					map_width;
	char				*no_texture;
	char				*so_texture;
	char				*we_texture;
	char				*ea_texture;
	int					floor_color;
	int					ceiling_color;
	int					height;
	int					width;
	int					open_door;
	double				p_x;
	double				p_y;
	double				m_x;
	double				m_y;
	int					dir_y;
	int					dir_x;
	double				dir;
	char				trend;
	void				*img;
	void				*img1;
	double				fov;
	int					mouse_x;
	int					mouse_y;
	double				start_x;
	double				start_y;
	double				end_x;
	double				end_y;
	t_key				*key;
	t_img				tex_no;
	t_img				tex_so;
	t_img				tex_we;
	t_img				tex_ea;
	t_img				*imgs;
	double				mini_m_w;
	double				mini_m_h;
	char				*door_texture;
	t_img				tex_door;
	double				h_door_dis_x;
	double				h_door_dis_y;
	double				v_door_dis_x;
	double				v_door_dis_y;
	double				v_door_dis;
	double				h_door_dis;
	double				f_door_dis;
	struct s_sprites	*anim;
}	t_cub;

int		applly_map(t_cub *cub, t_img **img);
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
int		ft_move_mouse(int x, int y, t_cub *cub);
int		main_draw(t_cub *cub);
void	my_mlx_pixel_put(t_img *img, int x, int y, int color);
void	ft_init_minim(t_cub *cub);
void	ft_help_inter_h(t_cub *cub, t_ray *ray, double nx_s_y, double nx_s_x);
void	ft_help_inter_v(t_cub *cub, t_ray *ray, double nx_s_y, double nx_s_x);
void	ft_move_x(t_cub *cub, double next_px, int edg);
void	ft_move_d(t_cub *cub, double next_px, double next_py, double new_dir);
void	ft_move_a(t_cub *cub, double next_px, double next_py, double new_dir);
void	ft_move_w(t_cub *cub, double next_px, double next_py, double new_dir);
void	ft_move_s(t_cub *cub, double next_px, double next_py, double new_dir);
int		ft_help_press(t_cub *cub, double next_px, double next_py, int edg);
void	ft_move_x(t_cub *cub, double next_px, int edg);
int		press_x(t_cub *cub);
int		clear_win(t_cub *cub);
void	ft_init_all(t_ray *ray);
void	my_mlx_pixel_put(t_img *img, int x, int y, int color);
void	ft_help_init_b(t_ray *ray, t_cub *cub);
int		ft_help_normi(t_cub *cub);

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
void	load_texture(t_img *img, void *mlx_ptr, char *path, t_cub *cub);
void	load_all_textures(t_cub *cub);
void	draw_textured_wall(t_cub *cub, t_img *img, t_ray *ray, int start);
int		check_doors(t_cub *cub);
int		check_valid_doors(t_cub *cub);
int		is_door(t_cub *cub, t_ray *ray);
int		tex_help_n(t_img *tex, double wall_hit);
void	init_frames(t_sprites *anim);
void	load_all_sprite_frames(t_sprites *anim, void *mlx_ptr, t_cub *cub);
void	draw_animated_sprite(t_sprites *anim, t_img *img);
void	ft_bzero(void *s, size_t n);

#endif