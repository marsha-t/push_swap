/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_bonus.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mateo <mateo@student.42abudhabi.ae>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/29 10:35:44 by mateo             #+#    #+#             */
/*   Updated: 2024/02/23 09:15:07 by mateo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CHECKER_H

# define CHECKER_H

# include <stdlib.h>
# include <unistd.h>
# include <limits.h>
# include "libft/libft.h"

typedef struct s_stack
{
	struct s_stack	*next;
	int				nbr;
}	t_stack;


// checks_bonus.c 
int	ft_isdigit(char *str);
int	ft_is_dup(int n, t_stack *start);
int	ft_checks(char *str, t_stack **start);

// lst_op_bonus.c 
t_stack	*ft_lstnew(int nbr);
void	ft_lstadd(t_stack **start, t_stack **end, t_stack *new);
int	ft_lstfree(t_stack **start, int error);

// create_st_a_bonus.c 
t_stack	*ft_st_a(int argc, char **argv);

// check_sort_bonus.c
int	ft_check_sorted(t_stack *stack);

// do_op_bonus.c
int	ft_do_op(t_stack **stack_a, t_stack **stack_b, char *str);

// operations_bonus.c
void	ft_do_s(t_stack **stack);
void	ft_do_p(t_stack **src, t_stack **dest);
void	ft_do_r(t_stack **stack);
void	ft_do_rr(t_stack **stack);


#endif