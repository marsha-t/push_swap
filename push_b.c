/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_b.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mateo <mateo@student.42abudhabi.ae>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/21 14:39:52 by mateo             #+#    #+#             */
/*   Updated: 2024/02/21 14:43:20 by mateo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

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

int	ft_cheapest_rb(t_meta *meta, int a_nbr, t_stack *stack_b)
{
	int	j;
	int	rb;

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

int	ft_combine_steps(int ra, int rb)
{
	int	steps;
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
	int	rb;
	int	steps;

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
	int	joint;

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
