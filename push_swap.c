/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mateo <mateo@student.42abudhabi.ae>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/29 10:35:29 by mateo             #+#    #+#             */
/*   Updated: 2024/02/04 17:11:21 by mateo            ###   ########.fr       */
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
// ft_atoi modified to return a long 
long	ft_atoi(const char *str)	// oi: no need to check for whitespace? check that it is numeric 
{
	long long	r;
	long long	x;
	int			s;

	s = 1;
	r = 0;
	while ((*str == 32) || (*str >= 9 && *str <= 13))
		str++;
	if ((*str == '-') || (*str == '+'))
	{
		if (*str == '-')
			s = -1;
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
		new->prev = (*end);
		(*end) = new;
	}
}

/* NEW FUNCTIONS */ 
void	ft_lstfree(t_stack **start, int error)	// if using meta, need to free meta as well 
{
	t_stack *current;
	t_stack *next;

	current = *start;
		while (current)
		{
			next = current->next;
			free(current);
			current = next;
		}
	if (error == 1)
	{
		write(1, "Error\n", 6);
	}
	
}

/* ft_dup_minmax checks for duplicates in given arguments */
int	ft_is_dup(int n, t_stack *start, t_meta *meta)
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
t_stack	*ft_create_st_a(int argc, char **argv, t_meta *meta)
{
	t_stack	*start;		// oi: many variables
	t_stack *end;
	t_stack *new;
	long	n;
	int		i;

	start = 0;
	end = 0;
	i = 1;
	while (i < argc)
	{
		if (ft_isdigit(argv[i][0]) && (ft_atoi(argv[i]) >= INT_MIN && ft_atoi(argv[i]) <= INT_MAX))	// oi: check for only numeric arguments and in INT range
		{
			n = ft_atoi(argv[i]);			// oi: shift checking into separate function?
			if (ft_is_dup((int) n, start))
				return (0);
			new = ft_lstnew((int) n);
			ft_lstadd_back(&start, &end, new);
		}
		else
			return (0);
		i++;
	}
	return (start);
}

// int	ft_check_sorted(t_stack *stack)
// {
	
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
	stack_a = ft_create_st_a(argc, argv, &meta);
	if (!stack_a)
		ft_lstfree(&stack_a, 1);
	// while (!ft_rot_sort())

	printf("%d, %d, %d, %d\n", stack_a->nbr, stack_a->next->nbr, stack_a->next->next->nbr, stack_a->next->next->next->nbr);
	// oi: run checks on stack a - if error, free and print error messgae
	// oi: check whether circular sorted 
	// oi: free
	ft_lstfree(&stack_a, 0);
	return (0);
}