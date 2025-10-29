BNAME = cub3D_bonus

CC = cc

CFLAGS = -Wall -Wextra -Werror

BSRC = 	cub_bonus.c\
 		rycasting/builde_map_bonus.c\
		rycasting/ft_set_bonus.c\
		rycasting/ft_mouvment_bonus.c\
		rycasting/ft_intersection_bonus.c\
		rycasting/ft_help_bonus.c\
		rycasting/ft_rot_mouse_bonus.c\
		rycasting/ft_mini_map_bonus.c\
		rycasting/ft_help_move_bonus.c\
		rycasting/ft_animated_sprites.c\
		gnl/get_next_line_bonus.c\
		gnl/get_next_line_utils_bonus.c\
    	parsing/parsing_bonus.c\
		parsing/check_file_ext_bonus.c\
		parsing/parse_map_file_bonus.c\
    	parsing/parsing_utils_bonus.c\
		parsing/parse_map_file1_bonus.c parsing/ft_bzero_bonus.c\
		parsing/parse_map_file2_bonus.c parsing/door_bonus.c\
    	parsing/parse_map_file3_bonus.c parsing/parse_map_file4_bonus.c\
		parsing/clean_bonus.c parsing/parsing_utils1_bonus.c\
		parsing/ft_split_bonus.c parsing/load_textures_bonus.c\

BOSRC = $(BSRC:.c=.o)

BHEADER = cub3d_bonus.h
GNLHEADER = gnl/get_next_line_bonus.h

MLX_DIR = ../minilibx-linux
MLX = $(MLX_DIR)/libmlx.a
MLXFLAGS = -L$(MLX_DIR) -lmlx -lXext -lX11 -lm

all : $(BNAME)

%.o: %.c $(BHEADER) $(GNLHEADER)
	@$(CC) -c $< $(CFLAGS) -o $@
	@echo "Compiling" $< "to" $@

$(BNAME) : $(BOSRC)
	@$(CC) $(CFLAGS) $(BOSRC) $(MLX) $(MLXFLAGS) -o $(BNAME)

clean:
	@rm -f $(BOSRC)

fclean: clean
	@rm -f $(BNAME)

re: fclean all

.PHONY: clean

