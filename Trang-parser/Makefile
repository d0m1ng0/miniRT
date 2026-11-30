
NAME	=	miniRT

CC	=	cc
CFLAGS	=	-Wall -Wextra -Werror 
MLX_FLAGS	=	-L$(MLX_DIR) -lmlx -lXext -lX11
RM	=	rm -f

LIBFT_DIR	=	libft
LIBFT_A		=	$(LIBFT_DIR)/libft.a

MLX_DIR		=	minilibx-linux
MLX_LIB		=	$(MLX_DIR)/libmlx.a

INC		=	-I. -I$(LIBFT_DIR) -I$(MLX_DIR)

SRC	=	$(wildcard *.c)

OBJ	=	$(SRC:.c=.o)

all	: $(NAME)

$(LIBFT_A)	:
	@echo "Making libft"
	@make -C $(LIBFT_DIR)

$(MLX_LIB)	:
	@echo "Making minilibx"
	@make -C $(MLX_DIR)

$(NAME)	: $(OBJ) $(LIBFT_A) $(MLX_LIB)
	@$(CC) $(CFLAGS) $(OBJ) $(LIBFT_A) $(MLX_FLAGS) -o $(NAME)
	@echo "miniRT compiled successfully!"

%.o	: %.c miniRT.h
	$(CC) $(CFLAGS) $(INC) -c $< -o $@

clean	:
	$(RM) $(OBJ)
	make -C $(LIBFT_DIR) clean
	make -C $(MLX_DIR) clean	

fclean	: clean
	$(RM) $(NAME)
	make -C $(LIBFT_DIR) fclean
	make -C $(MLX_DIR) clean	

re	: fclean all

.PHONY	: all clean fclean re
