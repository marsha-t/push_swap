/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mateo <mateo@student.42abudhabi.ae>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/29 10:35:44 by mateo             #+#    #+#             */
/*   Updated: 2024/02/21 15:25:58 by mateo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H

# define PUSH_SWAP_H

# include <stdlib.h>
# include <unistd.h>
# include <limits.h>

typedef struct s_stack
{
	struct s_stack	*next;
	struct s_stack	*prev;
	int				nbr;
}	t_stack;

typedef struct s_meta
{
	int	argc;
	int a_size; 
	int b_size;
	int	a_min;
	int a_max;
	int	b_min;
	int	b_max;
	int ra;
	int rb;
	int steps;
}	t_meta;

int		ft_isdigit(char *str);
long	ft_atoi(const char *str);
int		ft_is_dup(int n, t_stack *start);
t_stack	*ft_create_st_a(int argc, char **argv, t_meta **meta);

t_stack	*ft_lstnew(int nbr);
void	ft_lstadd_back(t_stack **start, t_stack **end, t_stack *new);
int		ft_lstfree(t_stack **start, t_meta **meta, int error, int meta_only);

void	ft_do_sa(t_stack **stack);
void	ft_do_r(t_stack **stack, int n);
void	ft_do_rr(t_stack **stack, int n);
void	ft_print_op(char *str, int n);

void	ft_do_pb(t_meta **meta, t_stack **stack_a, t_stack **stack_b);
int		ft_cheapest_rb(t_meta *meta, int a_nbr, t_stack *stack_b);
int		ft_combine_steps(int ra, int rb);
void	ft_cheapest_pb(t_meta **meta, t_stack *stack_a, t_stack *stack_b);
void	ft_do_cheapest_pb(t_meta **meta, t_stack **stack_a, t_stack **stack_b);

int		ft_strlen(char *str);
int		ft_abs(int x);

int		ft_min(t_stack *stack);
int		ft_max(t_stack *stack);
t_meta	*ft_create_meta(int argc);

void	ft_sort_3(t_stack **stack_a);
void	ft_do_pa(t_meta **meta, t_stack **stack_a, t_stack **stack_b);
int		ft_cheapest_pa(t_meta *meta, t_stack *stack_a, int b_nbr);
void	ft_push_back(t_meta **meta, t_stack **stack_a, t_stack **stack_b);

int		ft_check_sorted(t_stack *stack);
int		ft_rot_sort(t_stack *stack_a, t_meta *meta, int sort);

#endif