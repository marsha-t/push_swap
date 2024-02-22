NAME = push_swap
LIBFT = libft.a
LIBFT_DIR = libft
CFLAGS = -Wall -Wextra -Werror
CFILES = basic_ft.c cheap_pb.c check_sort.c do_cheap_pb.c do_pa.c do_pb.c final_sort.c meta.c operations.c push_swap.c
OFILES = ${CFILES:.c=.o}
COMMON_CFILES = checks.c create_st_a.c lst_op.c
COMMON_OFILES = ${COMMON_CFILES:.c=.o}
BONUS = checker
BONUS_CFILES = checker_bonus.c
BONUS_OFILES = ${BONUS_CFILES:.c=.o}

INCLUDE = -L ./libft -lft

all: $(NAME)

%o: %c 
	cc ${CFLAGS} -c $< -o ${<:.c=.o}

$(NAME): $(LIBFT) $(OFILES) $(COMMON_OFILES)
	cc $(CFLAGS) $(OFILES) $(COMMON_OFILES) -o $(NAME) $(INCLUDE)

$(LIBFT):
	make -C $(LIBFT_DIR)

$(BONUS): $(LIBFT) $(BONUS_OFILES) $(COMMON_OFILES)
	cc $(CFLAGS) $(BONUS_OFILES) $(COMMON_OFILES) -o $(BONUS) $(INCLUDE)
	
bonus: $(BONUS)

clean: 
	rm -f $(OFILES) $(COMMON_OFILES) $(BONUS_OFILES) 
	make -C $(LIBFT_DIR) clean

fclean: clean
	rm -f $(NAME) $(BONUS)

re: fclean all

.PHONY: all clean fclean re bonus

