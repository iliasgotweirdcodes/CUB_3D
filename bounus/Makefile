
NAME = cub3D_bonus

CC = cc
CFLAGS = -Wall -Wextra -Werror #-fsanitize=address -g3

SRC = 	cub_bonus.c\
 		rycasting/builde_map_bonus.c\
		rycasting/ft_set_bonus.c\
		rycasting/ft_mouvment_bonus.c\
		rycasting/ft_intersection_bonus.c\
		rycasting/ft_help_bonus.c\
		gnl/get_next_line.c gnl/get_next_line_utils.c \
    	parsing/parsing.c parsing/check_file_ext.c parsing/parse_map_file.c \
    	parsing/parsing_utils.c parsing/parse_map_file1.c parsing/parse_map_file2.c \
    	parsing/parse_map_file3.c parsing/clean.c parsing/ft_split.c\

OSRC = $(SRC:.c=.o)

HEADER = cub3d.h

MLX_DIR = ./minilibx-linux
MLX = $(MLX_DIR)/libmlx.a
MLXFLAGS = -L$(MLX_DIR) -lmlx -lXext -lX11 -lm

all : $(NAME)

%.o : %.c $(HEADER)
	@$(CC) -c $< $(CFLAGS) -o $@
	@echo "Compiling" $< "to" $@

$(NAME) : $(OSRC)
	@$(CC) $(CFLAGS) $(OSRC) $(MLX) $(MLXFLAGS) -o $(NAME)

clean:
	@rm -f $(OSRC)

fclean: clean
	@rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re

