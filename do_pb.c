/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   do_pb.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mateo <mateo@student.42abudhabi.ae>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/22 05:06:56 by mateo             #+#    #+#             */
/*   Updated: 2024/02/22 06:29:58 by mateo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	ft_do_pb_meta(t_meta **meta, int nbr, t_stack **stack_a)
{
	if ((*meta)->b_size == 0)
	{
		(*meta)->b_max = nbr;
		(*meta)->b_min = nbr;
	}
	else
	{
		if (nbr > (*meta)->b_max)
			(*meta)->b_max = nbr;
		else if (nbr < (*meta)->b_min)
			(*meta)->b_min = nbr;
	}
	(*meta)->a_size -= 1;
	(*meta)->b_size += 1;
	if (nbr == (*meta)->a_min)
		(*meta)->a_min = ft_min(*stack_a);
	else if (nbr == (*meta)->a_max)
		(*meta)->a_max = ft_max(*stack_a);
}

void	ft_do_pb_b(int b_size, t_stack **temp, t_stack **stack_b)
{
	(*temp)->next = (*stack_b);
	if (b_size == 1)
	{
		(*temp)->prev = (*stack_b);
		(*stack_b)->next = *temp;
	}
	else
	{
		(*temp)->prev = (*stack_b)->prev;
		(*stack_b)->prev->next = *temp;
	}
	(*stack_b)->prev = *temp;
	(*stack_b) = *temp;
}

void	ft_do_pb(t_meta **meta, t_stack **stack_a, t_stack **stack_b)
{
	t_stack	*temp;

	temp = *stack_a;
	*stack_a = (*stack_a)->next;
	(*stack_a)->prev = temp->prev;
	temp->prev->next = *stack_a;
	if ((*meta)->b_size == 0)
	{
		(*stack_b) = temp;
		temp->next = 0;
		temp->prev = 0;
	}
	else
		ft_do_pb_b((*meta)->b_size, &temp, stack_b);
	ft_do_pb_meta(meta, temp->nbr, stack_a);
}
