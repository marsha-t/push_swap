/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_bonus.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mateo <mateo@student.42abudhabi.ae>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/29 10:35:44 by mateo             #+#    #+#             */
/*   Updated: 2024/02/27 16:53:54 by mateo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CHECKER_BONUS_H

# define CHECKER_BONUS_H

# include <stdlib.h>
# include <unistd.h>
# include <limits.h>
# include "libft/libft.h"

typedef struct s_stack
{
	struct s_stack	*next;
	int				nbr;
}	t_stack;

// Execute checks
int		ft_isdigit(char *str);
int		ft_is_dup(int n, t_stack *start);
int		ft_checks(char *str, t_stack **start);

// List operations
t_stack	*ft_lstnew(int nbr);
void	ft_lstadd(t_stack **start, t_stack **end, t_stack *new);
int		ft_lstfree(t_stack **start, int error);

// Create stack a
t_stack	*ft_parse_direct(int argc, char **argv);
t_stack	*ft_parse_arrstr(char **argv);
void	ft_free_arrstr(char **argv);
t_stack	*ft_parse_str(char **argv);
t_stack	*ft_parse_args(int argc, char **argv);

// Check whether sorted
int		ft_check_sorted(t_stack *stack);

// Read instruction and call on function to execute
void	ft_swap(char *str, t_stack **stack_a, t_stack **stack_b);
void	ft_push(char *str, t_stack **stack_a, t_stack **stack_b);
void	ft_rotate(char *str, t_stack **stack_a, t_stack **stack_b);
void	ft_revrotate(char *str, t_stack **stack_a, t_stack **stack_b);
int		ft_do_op(t_stack **stack_a, t_stack **stack_b, char *str);

// Execute operations
void	ft_do_s(t_stack **stack);
void	ft_do_p(t_stack **src, t_stack **dest);
void	ft_do_r(t_stack **stack);
void	ft_do_rr(t_stack **stack);

// Execute operations and check whether sorted
int		ft_do_and_check(char *op, t_stack **stack_a, t_stack **stack_b);

#endif