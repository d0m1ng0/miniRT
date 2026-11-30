
NAME	=	miniRT

CC	=	cc
CFLAGS	=	-Wall -Wextra -Werror
RM	=	rm -f

LIBFT_DIR	=	libft
LIBFT_A		=	$(LIBFT_DIR)/libft.a
INC		=	-I. -I$(LIBFT_DIR)

SRC	=	$(wildcard src/*.c)

OBJ	=	$(SRC:.c=.o)

all	: $(NAME)

$(LIBFT_A)	:
	@echo "Making libft"
	@make -C $(LIBFT_DIR)

$(NAME)	: $(OBJ) $(LIBFT_A)
	@$(CC) $(CFLAGS) $(OBJ) $(LIBFT_A) -lm -o $(NAME)
	@echo "miniRT compiled successfully!"

%.o	: %.c miniRT.h
	$(CC) $(CFLAGS) $(INC) -c $< -o $@

clean	:
	$(RM) $(OBJ)
	make -C $(LIBFT_DIR) clean

fclean	: clean
	$(RM) $(NAME)
	make -C $(LIBFT_DIR) fclean

re	: fclean all

.PHONY	: all clean fclean re
