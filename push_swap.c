/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mateo <mateo@student.42abudhabi.ae>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/29 10:35:29 by mateo             #+#    #+#             */
/*   Updated: 2024/02/04 21:11:00 by mateo            ###   ########.fr       */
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
		while (current)
		{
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
	return (start);
}

int	ft_check_sorted(t_stack *stack)
{
	t_stack	*current;
	
	current = stack;
	while (current->next)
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

void	ft_do_r(t_stack **stack)
{
	*stack = (*stack)->next;
}
// void	ft_do_rr(t_stack **stack)
// {
// 	*stack = 
// }
t_meta	*ft_create_meta(void)
{
	t_meta *meta;
	meta = malloc(sizeof(t_meta));
	(meta)->a_max = 0;
	(meta)->a_min = 0;
	(meta)->b_max = 0;
	(meta)->b_min = 0;
}

int	main(int argc, char **argv)
{
	t_stack	*stack_a;
	t_meta	*meta;
	
	if (argc == 1)
		return (0);
	meta = ft_create_meta();
	if (!meta)
		return (ft_lstfree(&stack_a, &meta, 1, 1));
	stack_a = ft_create_st_a(argc, argv, &meta);
	if (!stack_a)
		return (ft_lstfree(&stack_a, &meta, 1, 0));
	// while (!ft_rot_sort())

	printf("%d, %d, %d, %d\n", stack_a->nbr, stack_a->next->nbr, stack_a->next->next->nbr, stack_a->next->next->next->nbr);
	printf("%d, %d\n", meta->a_min, meta->a_max);
	printf("%d\n", ft_check_sorted(stack_a));
	ft_do_ra(&stack_a);
	printf("after rotation: %d, %d, %d, %d\n", stack_a->nbr, stack_a->next->nbr, stack_a->next->next->nbr, stack_a->next->next->next->nbr);
	
	// oi: run checks on stack a - if error, free and print error messgae
	// oi: check whether circular sorted 
	// oi: free
	return (ft_lstfree(&stack_a, &meta, 0, 0));
}