/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   final_sort.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mateo <mateo@student.42abudhabi.ae>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/21 14:38:24 by mateo             #+#    #+#             */
/*   Updated: 2024/02/21 14:42:25 by mateo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	ft_sort_3(t_stack **stack_a)
{
	int	nbr;
	int	next;
	int	prev;

	nbr = (*stack_a)->nbr;
	next = (*stack_a)->next->nbr;
	prev = (*stack_a)->prev->nbr;
	if ((nbr < next && nbr < prev && next > prev) \
		|| (nbr > next && nbr < prev && next < prev) \
		|| (nbr > next && nbr > prev && next > prev))
	{
		ft_do_sa(stack_a);
		ft_print_op("sa", 1);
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

int	ft_cheapest_pa(t_meta *meta, t_stack *stack_a, int b_nbr)
{
	int	i;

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
	int	i;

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