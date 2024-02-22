NAME = push_swap
LIBFT = libft.a
LIBFT_DIR = libft
CFLAGS = -Wall -Wextra -Werror
CFILES = basic_ft.c cheap_pb.c check_sort.c do_cheap_pb.c do_pa.c do_pb.c final_sort.c lst_op.c meta.c operations.c pass_arg.c push_swap.c
BONUS = checker
BONUS_CFILES = checker.c
OFILES = ${CFILES:.c=.o}
BONUS_OFILES = ${BONUS_CFILES:.c=.o}
INCLUDE = -L ./libft -lft

all: $(NAME)

%o: %c 
	cc ${CFLAGS} -c $< -o ${<:.c=.o}

$(NAME): $(LIBFT) $(OFILES)
	cc $(CFLAGS) $(OFILES) -o $(NAME) $(INCLUDE)

$(LIBFT):
	make -C $(LIBFT_DIR)

$(BONUS): $(LIBFT) $(BONUS_OFILES)
	cc $(CFLAGS) $(BONUS_OFILES) -o $(BONUS) $(INCLUDE)
	
bonus: $(BONUS)

clean: 
	rm -f $(OFILES) $(BONUS_OFILES) 
	make -C $(LIBFT_DIR) clean

fclean: clean
	rm -f $(NAME) $(BONUS)

re: fclean all

.PHONY: all clean fclean re bonus

