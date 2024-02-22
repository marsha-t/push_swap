/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   do_pa.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mateo <mateo@student.42abudhabi.ae>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/22 05:43:04 by mateo             #+#    #+#             */
/*   Updated: 2024/02/22 06:28:02 by mateo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	ft_do_pa_meta(t_meta **meta, int nbr, t_stack **stack_b)
{
	(*meta)->a_size += 1;
	(*meta)->b_size -= 1;
	if (nbr > (*meta)->a_max)
		(*meta)->a_max = nbr;
	else if (nbr < (*meta)->a_min)
		(*meta)->a_min = nbr;
	if ((*meta)->b_size > 0)
	{
		if (nbr == (*meta)->b_min)
			(*meta)->b_min = ft_min(*stack_b);
		else if (nbr == (*meta)->b_max)
			(*meta)->b_max = ft_max(*stack_b);
	}
}

void	ft_do_pa(t_meta **meta, t_stack **stack_a, t_stack **stack_b)
{
	t_stack	*temp;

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
	ft_do_pa_meta(meta, temp->nbr, stack_b);
}
