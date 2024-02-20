/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mateo <mateo@student.42abudhabi.ae>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/29 10:35:29 by mateo             #+#    #+#             */
/*   Updated: 2024/02/20 14:37:54 by mateo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stdio.h>

/* ORIGINAL LIBFT FUNCTIONS*/

int	ft_isdigit(int c)
{
	if ((c >= '0') && (c <= '9'))
		return (1);
	else
		return (0);
}

/* MODIFIED LIBFT FUNCTIONS WITH SAME NAMES */
/* ft_atoi modified to return a long and deal with arbitrary number of +/- */
long	ft_atoi(const char *str) 
{
	long long	r;
	long long	x;
	int			s;

	s = 1;
	r = 0;
	while ((*str == 32) || (*str >= 9 && *str <= 13))
		str++;
	while ((*str == '-') || (*str == '+'))
	{
		if (*str == '-')
			s *= -1;
		str++;
	}
	while ((*str >= '0') && (*str <= '9'))
	{
		x = r;
		r = r * 10 + (*str - '0') * s;
		str++;
		if ((r > x) && (s < 0))
			return (0);
		if ((r < x) && (s > 0))
			return (-1);
	}
	return (r);
}

t_stack	*ft_lstnew(int nbr)
{
	t_stack	*new;

	new = (t_stack *)malloc(sizeof(t_stack));
	if (new)
	{
		new->nbr = nbr;
		new->next = 0;
		new->prev = 0;
	}
	return (new);
}

void	ft_lstadd_back(t_stack **start, t_stack **end, t_stack *new)
{
	if (!(*start))
	{
		*start = new;
		*end = new;
	}
	else
	{
		(*end)->next = new;
		new->prev = (*end);
		(*end) = new;
	}
}

/* NEW FUNCTIONS */ 

int	ft_lstfree(t_stack **start, t_meta **meta, int error, int meta_only)
{
	t_stack *current;
	t_stack *next;

	if (meta_only == 0)
	{
		current = *start;
		next = current->next;
		while (next != *start)
		{
			printf("free node: %d\n", current->nbr);
			next = current->next;
			free(current);
			current = next;
		}
	}
	free(*meta);
	meta = 0;
	if (error == 1)
		write(1, "Error\n", 6);
	return (0);
}

int	ft_is_dup(int n, t_stack *start)
{
	while (start)
	{
		if (start->nbr == n)
			return (1);
		start = start->next;
	}	
	return (0);
}
/* Create circular list for stack a*/
t_stack	*ft_create_st_a(int argc, char **argv, t_meta **meta)
{
	t_stack	*start;
	t_stack *end;
	t_stack *new;
	int		i;
	long	n;

	start = 0;
	end = 0;
	i = 1;
	while (i < argc)
	{
		n = ft_atoi(argv[i]);
		if (ft_isdigit(argv[i][0]) && (n >= INT_MIN && n <= INT_MAX) && !ft_is_dup((int) n, start))
		{
			if (i == 1)
			{
				(*meta)->a_min = n;
				(*meta)->a_max = n;
			}
			if (i > 1 && (n > (*meta)->a_max))
				(*meta)->a_max = n;
			if (i > 1 && (n < (*meta)->a_min))
				(*meta)->a_min = n;
			new = ft_lstnew((int) n);
			if (!new)
				return (0);
			ft_lstadd_back(&start, &end, new);
		}
		else
			return (0);
		i++;
	}
	end->next = start;
	start->prev = end;
	return (start);
}

int	ft_check_sorted(t_stack *stack)
{
	t_stack	*current;
	
	current = stack;
	while (current->next != stack)
	{
		if (current->nbr > current->next->nbr)
			return (0);
		current = current->next;
	}
	return (1);
}

void	ft_do_sa(t_stack **stack)
{
	int temp; 

	temp = (*stack)->nbr;
	(*stack)->nbr = (*stack)->next->nbr;
	(*stack)->next->nbr = temp;
}

void	ft_do_r(t_stack **stack, int n)
{
	while (n--)
		*stack = (*stack)->next;
}

void	ft_do_rr(t_stack **stack, int n)
{
	while (n--)
		*stack = (*stack)->prev;
}

int	ft_min(t_stack *stack)
{
	int min;
	t_stack *current;
	
	current = stack;
	min = stack->nbr;
	current = current->next;
	while (current != stack)
	{
		if (current->nbr < min)
			min = current->nbr;
		current = current->next;
	}
	return (min);
}
int	ft_max(t_stack *stack)
{
	int max;
	t_stack *current;
	
	current = stack;
	max = stack->nbr;
	current = current->next;
	while (current != stack)
	{
		if (current->nbr > max)
			max = current->nbr;
		current = current->next;
	}
	return (max);
}
void	ft_do_pb(t_meta **meta, t_stack **stack_a, t_stack **stack_b)
{
	t_stack *temp;
	
	temp = *stack_a;
	*stack_a = (*stack_a)->next;
	(*stack_a)->prev = temp->prev;
	temp->prev->next = *stack_a;
	if ((*meta)->b_size == 0)
	{
		(*stack_b) = temp;
		temp->next = 0;
		temp->prev = 0;
		(*meta)->b_max = temp->nbr;
		(*meta)->b_min = temp->nbr;
	}
	else
	{
		temp->next = (*stack_b);
		if ((*meta)->b_size == 1)
		{
			temp->prev = (*stack_b);
			(*stack_b)->next = temp;
		}
		else
		{
			temp->prev = (*stack_b)->prev;
			(*stack_b)->prev->next = temp;
		}
		(*stack_b)->prev = temp;
		(*stack_b) = temp;
		if (temp->nbr > (*meta)->b_max)
			(*meta)->b_max = temp->nbr;
		else if (temp->nbr < (*meta)->b_min)
			(*meta)->b_min = temp->nbr;
	}
	(*meta)->a_size -= 1;
	(*meta)->b_size += 1;
	if (temp->nbr == (*meta)->a_min)
		(*meta)->a_min = ft_min(*stack_a);
	else if (temp->nbr == (*meta)->a_max)
		(*meta)->a_max = ft_max(*stack_a);
}

void	ft_do_pa(t_meta **meta, t_stack **stack_a, t_stack **stack_b) 
{
	t_stack *temp;
	
	temp = *stack_b;
	if ((*meta)->b_size > 1)
	{
		*stack_b = (*stack_b)->next;
		(*stack_b)->prev = temp->prev;
	}
	temp->prev->next = *stack_b;
	temp->next = (*stack_a);
	temp->prev = (*stack_a)->prev;
	(*stack_a)->prev->next = temp;
	(*stack_a)->prev = temp;
	(*stack_a) = temp;
	(*meta)->a_size += 1;
	(*meta)->b_size -= 1;
	if (temp->nbr > (*meta)->a_max)
		(*meta)->a_max = temp->nbr;
	else if (temp->nbr < (*meta)->a_min)
		(*meta)->a_min = temp->nbr;
	if ((*meta)->b_size > 0)
	{
		if (temp->nbr == (*meta)->b_min)
			(*meta)->b_min = ft_min(*stack_b);
		else if (temp->nbr == (*meta)->b_max)
			(*meta)->b_max = ft_max(*stack_b);
	}
}

t_meta	*ft_create_meta(int argc)
{
	t_meta *meta;
	meta = malloc(sizeof(t_meta));
	meta->argc = argc - 1;
	meta->a_size = argc - 1;
	meta->b_size = 0; 
	meta->steps = INT_MAX;
}

int ft_strlen(char *str)
{
	int i;
	
	i = 0;
	while (str[i])
		i++;
	return (i);
}

void	ft_print_op(char *str, int n)
{
	int i;
	int len;

	len = ft_strlen(str);
	i = 0;
	while (i < n)
	{
		write(1, str, len);
		write(1, "\n", 1);
		i++;
	}
}
int	ft_rot_sort(t_stack *stack_a, t_meta *meta)
{
	int	i;
	t_stack	*current;
	
	i = 0;
	current = stack_a;
	
	while (1)
	{
		if (current->nbr == meta->a_min)
			break;
		else
		{
			current = current->next;
			i++;
		}
	}
	if (ft_check_sorted(current) == 1 && meta->b_size == 0)
	{
		if (i <= (meta->argc / 2))
			ft_print_op("ra", i);
		else
			ft_print_op("rra", meta->argc - i);
		return (1);
	}
	else
		return (0);
}

int	ft_cheapest_rb(t_meta *meta, int a_nbr, t_stack *stack_b)
{
	int j;
	int rb;
	
	j = 0; 
	if ((a_nbr > meta->b_max) || (a_nbr < meta->b_min))
	{
		while (stack_b->nbr != meta->b_max)
		{
			stack_b = stack_b->next;
			j++;
		}
	}
	else
	{
		while (!(a_nbr > stack_b->nbr && a_nbr < stack_b->prev->nbr))
		{
			stack_b = stack_b->next;
			j++;
		}
	}
	if (j <= meta->b_size / 2)
		rb = j;
	else
		rb = -(meta->b_size - j);
	return (rb);	
}

int	ft_abs(int x)
{
	if (x < 0)
		return (-x);
	return (x);
}

int ft_combine_steps(int ra, int rb)
{
	int steps;
	int	joint;
	
	steps = 0;
	joint = 0;
	if (ra > 0 && rb > 0)
	{
		if (ra <= rb)
			joint = ra;
		else
			joint = rb;
		ra -= joint;
		rb -= joint;
	}
	else if (ra < 0 && rb < 0)
	{
		if (ra >= rb)
			joint = -ra;
		else
			joint = -rb;
		ra += joint;
		rb += joint;
	}
	steps = joint;
	if (ra != 0)
		steps += ft_abs(ra);
	if (rb != 0)
		steps += ft_abs(rb);
	return (steps);
}
void	ft_cheapest_pb(t_meta **meta, t_stack *stack_a, t_stack *stack_b)
{
	int	i;
	int	ra;
	int rb;
	int steps;
	
	i = 0; 
	while (i < (*meta)->a_size)
	{
		if (i <= (*meta)->a_size / 2)
			ra = i;
		else
			ra = -((*meta)->a_size - i);
		
		rb = ft_cheapest_rb(*meta, stack_a->nbr, stack_b);
		steps = ft_combine_steps(ra, rb);
		if (steps < (*meta)->steps)
		{
			(*meta)->steps = steps;
			(*meta)->ra = ra;
			(*meta)->rb = rb;
		}
		if (steps == 0)
			return ;
		i++;
		stack_a = stack_a->next;
	}
}

void	ft_do_cheapest_pb(t_meta **meta, t_stack **stack_a, t_stack **stack_b)
{
	int joint;
	
	if ((*meta)->ra >= 0 && (*meta)->rb >= 0)
	{
		if ((*meta)->ra <= (*meta)->rb)
			joint = (*meta)->ra;
		else
			joint = (*meta)->rb;
		ft_do_r(stack_a, joint);
		ft_do_r(stack_b, joint);
		ft_print_op("rr", joint);
		(*meta)->rb -= joint;
		(*meta)->ra -= joint;
	}
	else if ((*meta)->ra < 0 && (*meta)->rb < 0)
	{
		if ((*meta)->ra >= (*meta)->rb)
			joint = ft_abs((*meta)->ra);
		else
			joint = ft_abs((*meta)->rb);
		ft_do_rr(stack_a, joint);
		ft_do_rr(stack_b, joint);
		ft_print_op("rrr", joint);
		(*meta)->rb += joint;
		(*meta)->ra += joint;
	}
	if ((*meta)->ra > 0)
	{
		ft_do_r(stack_a, (*meta)->ra);
		ft_print_op("ra", (*meta)->ra);
	}
	else
	{
		ft_do_rr(stack_a, ft_abs((*meta)->ra));
		ft_print_op("rra", ft_abs((*meta)->ra));
	}	
	if ((*meta)->rb > 0)
	{
		ft_do_r(stack_b, (*meta)->rb);
		ft_print_op("rb", (*meta)->rb);
	}
	else
	{
		ft_do_rr(stack_b, ft_abs((*meta)->rb));
		ft_print_op("rrb", ft_abs((*meta)->rb));
	}
	ft_do_pb(meta, stack_a, stack_b);
	ft_print_op("pb", 1);
	(*meta)->steps = INT_MAX;
}


void	ft_sort_3(t_meta **meta, t_stack **stack_a, t_stack **stack_b)
{
	if ((*stack_a)->nbr < (*stack_a)->next->nbr && (*stack_a)->nbr < (*stack_a)->prev->nbr && (*stack_a)->next->nbr > (*stack_a)->prev->nbr)
	{
		ft_do_sa(stack_a);
		ft_print_op("sa", 1);
	}
	else if ((*stack_a)->nbr > (*stack_a)->next->nbr && (*stack_a)->nbr < (*stack_a)->prev->nbr && (*stack_a)->next->nbr < (*stack_a)->prev->nbr)
	{
		ft_do_sa(stack_a);
		ft_print_op("sa", 1);
	}
	else if ((*stack_a)->nbr > (*stack_a)->next->nbr && (*stack_a)->nbr > (*stack_a)->prev->nbr && (*stack_a)->next->nbr > (*stack_a)->prev->nbr)
	{
		ft_do_sa(stack_a);
		ft_print_op("sa", 1);
	}
}
int ft_cheapest_pa(t_meta *meta, t_stack *stack_a, int b_nbr)
{
	int i; 
	
	i = 0;
	if ((b_nbr > meta->a_max) || (b_nbr < meta->a_min))
	{
		while (stack_a->nbr != meta->a_min)
		{
			stack_a = stack_a->next;
			i++;
		}
	}
	else
	{
		while (!(b_nbr < stack_a->nbr && b_nbr > stack_a->prev->nbr))
		{
			stack_a = stack_a->next;
			i++;
		}
	}
	
	if (i <= meta->a_size / 2)
		return (i);
	else
		return (-meta->a_size + i);
}

void	ft_push_back(t_meta **meta, t_stack **stack_a, t_stack **stack_b)
{
	int i;
	
	while ((*meta)->b_size)
	{
		i = ft_cheapest_pa(*meta, *stack_a, (*stack_b)->nbr);
		if (i > 0)
		{
			ft_do_r(stack_a, i);
			ft_print_op("ra", i);
		}
		else
		{
			ft_do_rr(stack_a, -i);
			ft_print_op("rra", -i);
		}
		ft_do_pa(meta, stack_a, stack_b);
		ft_print_op("pa", 1);
	}
}

int	main(int argc, char **argv)
{
	t_stack	*stack_a;
	t_meta	*meta;
	t_stack *stack_b;

	if (argc == 1)
		return (0);
	meta = ft_create_meta(argc);
	if (!meta)
		return (ft_lstfree(&stack_a, &meta, 1, 1));
	stack_a = ft_create_st_a(argc, argv, &meta);
	if (!stack_a)
		return (ft_lstfree(&stack_a, &meta, 1, 0));
	while (!ft_rot_sort(stack_a, meta) && meta->a_size > 3)
	{
		if (meta->b_size == 0)
		{
			ft_do_pb(&meta, &stack_a, &stack_b);
			ft_do_pb(&meta, &stack_a, &stack_b);
			ft_print_op("pb", 2);
		}
		else
		{
			printf("top of stack_a and b: %d, %d\n", stack_a->nbr, stack_b->nbr);
			ft_cheapest_pb(&meta, stack_a, stack_b);
			ft_do_cheapest_pb(&meta, &stack_a, &stack_b);
		}
	}

	if (meta->a_size == 3 && meta->b_size > 0)
	{
		printf("top of stack_a and b: %d, %d\n", stack_a->nbr, stack_b->nbr);
		ft_sort_3(&meta, &stack_a, &stack_b);
	}
	if (meta->b_size > 0)
	{
		ft_push_back(&meta, &stack_a, &stack_b);
		ft_rot_sort(stack_a, meta);
	}
	return (ft_lstfree(&stack_a, &meta, 0, 0));
}