/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   meta.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mateo <mateo@student.42abudhabi.ae>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/21 14:34:22 by mateo             #+#    #+#             */
/*   Updated: 2024/02/22 05:29:50 by mateo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	ft_min(t_stack *stack)
{
	int		min;
	t_stack	*current;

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
	int		max;
	t_stack	*current;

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

t_meta	*ft_create_meta(int argc)
{
	t_meta	*meta;

	meta = malloc(sizeof(t_meta));
	meta->argc = argc - 1;
	meta->a_size = argc - 1;
	meta->b_size = 0;
	meta->steps = INT_MAX;
	return (meta);
}
