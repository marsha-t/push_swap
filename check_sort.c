/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_sort.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mateo <mateo@student.42abudhabi.ae>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/21 15:24:59 by mateo             #+#    #+#             */
/*   Updated: 2024/03/12 14:40:32 by mateo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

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

void	ft_sort_rot_sort(int i, t_meta *meta)
{
	if (i <= (meta->a_size / 2))
		ft_print_op("ra", i);
	else
		ft_print_op("rra", meta->a_size - i);
}

int	ft_rot_sort(t_stack *stack_a, t_meta *meta, int sort)
{
	int		i;
	t_stack	*current;

	i = 0;
	current = stack_a;
	while (1)
	{
		if (current->nbr == meta->a_min)
			break ;
		else
		{
			current = current->next;
			i++;
		}
	}
	if (ft_check_sorted(current) == 1 && sort == 1)
	{
		ft_sort_rot_sort(i, meta);
		return (2);
	}
	else if (ft_check_sorted(current) == 1)
		return (1);
	else
		return (0);
}

void	ft_not_rot_sort(t_meta **meta, t_stack **stack_a, t_stack **stack_b)
{
	if ((*meta)->b_size == 0)
	{
		ft_do_pb(meta, stack_a, stack_b);
		ft_do_pb(meta, stack_a, stack_b);
		ft_print_op("pb", 2);
	}
	else
	{
		ft_cheap_pb(meta, *stack_a, *stack_b);
		ft_do_cheap_pb(meta, stack_a, stack_b);
	}
}
