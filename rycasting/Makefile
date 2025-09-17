# NAME = cub3D

# CC = cc

# CFLAGS = -Wall -Wextra -Werror

# SRC = 	cub.c\
#  		getnextline/get_next_line_utils.c\
#  		getnextline/get_next_line.c\
#  		red_map.c\
#  		map_len.c\
#  		builde_map.c\
# 		ft_set.c\
# 		ft_mouvment.c\


# HEADER = cub.h

# MXFLAGS = -lmlx -framework OpenGL -framework AppKit

# OSRC = $(SRC:%.c=%.o)

# all : $(NAME)

# %.o : %.c $(HEADER)
# 	@$(CC) -c $< $(CFLAGS) -o $@
# 	@echo "Compiling" $< "to" $@

# $(NAME) : $(OSRC)
# 	@$(CC) $(CFLAGS) $(MXFLAGS) $(OSRC) -o $(NAME)

# clean:
# 	@rm -f $(OSRC)

# fclean: clean
# 	@rm -f $(NAME)

# re: fclean all

# .PHONY: clean

NAME = cub3D

CC = cc
CFLAGS = -Wall -Wextra -Werror #-fsanitize=address -g3

SRC = 	cub.c\
 		getnextline/get_next_line_utils.c\
 		getnextline/get_next_line.c\
 		red_map.c\
 		map_len.c\
 		builde_map.c\
		ft_set.c\
		ft_mouvment.c\
		ft_intersection.c\
		ft_help.c\

OSRC = $(SRC:.c=.o)

HEADER = cub.h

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

