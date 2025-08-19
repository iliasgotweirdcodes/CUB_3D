NAME = cub3D

CC = cc

CFLAGS = -Wall -Wextra -Werror

SRC = cub.c

HEADER = cub.h

# MXFLAGS = -lmlx -framework OpenGL -framework AppKit
# MXFLAGS = MLXFLAGS = -lmlx -lXext -lX11 -lm

OSRC = $(SRC:%.c=%.o)

all : $(NAME)

%.o : %.c $(HEADER)
	@$(CC) -c $< $(CFLAGS) -c -o $@
	@echo "Compiling" $< "to" $@

$(NAME) : $(OSRC)
	@$(CC) $(CFLAGS) $(MXFLAGS) $(OSRC) -o $(NAME)

clean:
	@rm -f $(OSRC)

fclean: clean
	@rm -f $(NAME)

re: fclean all

.PHONY: clean