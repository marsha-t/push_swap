NAME = push_swap
LIBFT = libft.a
LIBFT_DIR = libft
CFLAGS = -Wall -Wextra -Werror
CFILES = basic_ft.c cheap_pb.c create_st_a_meta.c check_sort.c do_cheap_pb.c do_pa.c do_pb.c final_sort.c meta.c operations.c push_swap.c checks.c  lst_op.c
OFILES = ${CFILES:.c=.o}
BONUS = checker
BONUS_CFILES = checker_bonus.c checks_bonus.c lst_op_bonus.c create_st_a_bonus.c check_sort_bonus.c do_op_bonus.c operations_bonus.c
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
	make -C $(LIBFT_DIR) fclean

re: fclean all

.PHONY: all clean fclean re bonus

