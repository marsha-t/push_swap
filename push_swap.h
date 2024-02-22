/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mateo <mateo@student.42abudhabi.ae>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/29 10:35:44 by mateo             #+#    #+#             */
/*   Updated: 2024/02/22 10:31:53 by mateo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H

# define PUSH_SWAP_H

# include <stdlib.h>
# include <unistd.h>
# include <limits.h>
# include "libft/libft.h"

typedef struct s_stack
{
	struct s_stack	*next;
	struct s_stack	*prev;
	int				nbr;
}	t_stack;

typedef struct s_meta
{
	int	argc;
	int	a_size;
	int	b_size;
	int	a_min;
	int	a_max;
	int	b_min;
	int	b_max;
	int	ra;
	int	rb;
	int	steps;
}	t_meta;

int		ft_isdigit(char *str);
int		ft_is_dup(int n, t_stack *start);
t_stack	*ft_minmax_lstnew(t_meta **meta, int i, long n);
int		ft_error_free(t_stack **start, t_meta **meta);
int		ft_checks(char *str, t_stack **start, t_meta **meta);
t_stack	*ft_create_st_a(int argc, char **argv, t_meta **meta);

t_stack	*ft_lstnew(int nbr);
void	ft_lstadd(t_stack **start, t_stack **end, t_stack *new, t_meta **meta);

int		ft_lstfree(t_stack **start, t_meta **meta, int error, int meta_only);

void	ft_do_sa(t_stack **stack);
void	ft_do_r(t_stack **stack, int n);
void	ft_do_rr(t_stack **stack, int n);
void	ft_print_op(char *str, int n);

// ft_do_pb
void	ft_do_pb_meta(t_meta **meta, int nbr, t_stack **stack_a);
void	ft_do_pb_b(int b_size, t_stack **temp, t_stack **stack_b);
void	ft_do_pb(t_meta **meta, t_stack **stack_a, t_stack **stack_b);

// cheapest_pb
int		ft_cheapest_rb(t_meta *meta, int a_nbr, t_stack *stack_b);
int		ft_combine_steps_r(int *ra, int *rb);
int		ft_combine_steps_rr(int *ra, int *rb);
int		ft_combine_steps(int ra, int rb);
void	ft_cheap_pb(t_meta **meta, t_stack *stack_a, t_stack *stack_b);

// do_cheap_pb
void	ft_do_cheap_pb_rr(t_meta **meta, t_stack **stack_a, t_stack **stack_b);
void	ft_do_cheap_pb_rrr(t_meta **meta, t_stack **stack_a, t_stack **stack_b);
void	ft_do_cheap_pb_ra(t_meta **meta, t_stack **stack_a);
void	ft_do_cheap_pb_rb(t_meta **meta, t_stack **stack_b);
void	ft_do_cheap_pb(t_meta **meta, t_stack **stack_a, t_stack **stack_b);

int		ft_abs(int x);

int		ft_min(t_stack *stack);
int		ft_max(t_stack *stack);
t_meta	*ft_create_meta(int argc);

void	ft_sort_3(t_stack **stack_a);
int		ft_cheap_pa(t_meta *meta, t_stack *stack_a, int b_nbr);
void	ft_push_back(t_meta **meta, t_stack **stack_a, t_stack **stack_b);
void	ft_final_sort(t_meta **meta, t_stack **stack_a, t_stack **stack_b);

void	ft_do_pa_meta(t_meta **meta, int nbr, t_stack **stack_b);
void	ft_do_pa(t_meta **meta, t_stack **stack_a, t_stack **stack_b);

int		ft_check_sorted(t_stack *stack);
void	ft_sort_rot_sort(int i, t_meta *meta);
int		ft_rot_sort(t_stack *stack_a, t_meta *meta, int sort);
void	ft_not_rot_sort(t_meta **meta, t_stack **stack_a, t_stack **stack_b);

#endif