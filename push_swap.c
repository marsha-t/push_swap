/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mateo <mateo@student.42abudhabi.ae>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/29 10:35:29 by mateo             #+#    #+#             */
/*   Updated: 2024/01/30 06:28:42 by mateo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stdio.h>

////////////////// ORIGINAL LIBFT FUNCTIONS
int	ft_atoi(const char *str)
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
////////////////// MODIFIED LIBFT FUNCTIONS WITH SAME NAMES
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

// void	ft_lstadd_front(t_stack **lst, t_stack *new)
// {
// 	if ((!lst) || (!new))
// 		return ;
// 	new->next = *lst;
// 	(*lst)->prev = new;
// 	*lst = new;
// }

void	ft_lstadd_back(t_list **start, t_list **end, t_list *new)
{
	t_list	*last;

	if ((!start) || (!new))
		return ;
	if (!(*start))
	{
		*start = new;
		*end = new;
	}
	else
	{
		last = ft_lstlast(*lst);
		last->next = new;
	}
}


int	main(int argc, char **argv)
{
	t_stack	*stack_a_start;
	t_stack *stack_a_end;

	stack_a_start = 0;
	stack_a_end = 0;
	while (--argc)
	{
		// ft_lstadd_front(&stack_a_start, ft_lstnew((int)ft_atoi(argv[argc])));
		ft_lstadd_back(&stack_a_start, &stack_a_end, ft_lstnew(ft_atoi(argv[argc])));
	}
	// stack_a_start->prev = ft_lstlast(stack_a_start);
	printf("%d, %d, %d\n", stack_a_start->nbr, stack_a_start->next->nbr, stack_a_start->next->next->nbr);
	printf("%d, %d, %d\n", stack_a_start->nbr, stack_a_start->next->nbr, stack_a_start->next->next->nbr);
	return (0);
}