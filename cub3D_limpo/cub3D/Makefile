NAME		= cub3D

CC			= cc
CFLAGS		= -Wall -Wextra -Werror -O3
INCLUDES	= -I includes -I $(LIBFT_DIR)/include -I $(MLX_DIR)

LIBFT_DIR	= libs/libft
MLX_DIR		= libs/minilibx-linux
LIBFT		= $(LIBFT_DIR)/libft.a
MLX			= $(MLX_DIR)/libmlx.a
LDFLAGS		= -L $(LIBFT_DIR) -lft -L $(MLX_DIR) -lmlx -lXext -lX11 -lm

SRC_DIR		= code
OBJ_DIR		= bin

SRCS		= main.c init.c textures_init.c clean.c input.c update.c \
			  parse.c parse_header.c parse_element.c parse_color.c \
			  parse_map.c parse_chars.c parse_walls.c \
			  ray_cast.c column_render.c render.c pixel_put.c libft_math.c
OBJS		= $(addprefix $(OBJ_DIR)/, $(SRCS:.c=.o))

HEADERS		= includes/types.h includes/libft_math.h includes/clean.h \
			  includes/init.h includes/parse.h includes/input.h \
			  includes/update.h includes/ray_cast.h includes/render.h

all: $(NAME)

$(NAME): $(OBJS) $(LIBFT) $(MLX)
	$(CC) $(CFLAGS) $(OBJS) $(LDFLAGS) -o $(NAME)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(HEADERS) | $(OBJ_DIR)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

$(MLX):
	$(MAKE) -C $(MLX_DIR)

bonus: all

clean:
	rm -rf $(OBJ_DIR)
	$(MAKE) -C $(LIBFT_DIR) clean
	-$(MAKE) -C $(MLX_DIR) clean

fclean: clean
	rm -f $(NAME)
	$(MAKE) -C $(LIBFT_DIR) fclean

re: fclean all

.PHONY: all clean fclean re bonus
