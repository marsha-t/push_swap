NAME = push_swap
# LIBFT = libft.a
# LIBFT_DIR = libft
CFLAGS = -Wall -Wextra -Werror
CFILES = push_swap.c 
OFILES = ${CFILES:.c=.o}

all: $(NAME)

%o: %c 
	cc ${CFLAGS} -c $< -o ${<:.c=.o}

$(NAME): 
	cc $(CFILES) -o $(NAME)

clean:
	rm -f $(NAME)

fclean: clean
	rm -f $(NAME)

re: fclean all

bonus: $(LIBFT) $(OFILES)
	cp $(LIBFT_DIR)/$(LIBFT) $(NAME)
	ar rcs $(NAME) $(OFILES)

.PHONY: all clean fclean re bonus
