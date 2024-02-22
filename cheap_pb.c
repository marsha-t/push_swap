/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cheap_pb.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mateo <mateo@student.42abudhabi.ae>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/21 14:39:52 by mateo             #+#    #+#             */
/*   Updated: 2024/02/22 05:33:47 by mateo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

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

int	ft_combine_steps_r(int *ra, int *rb)
{
	int	joint;

	joint = 0;
	if (*ra <= *rb)
		joint = *ra;
	else
		joint = *rb;
	*ra -= joint;
	*rb -= joint;
	return (joint);
}

int	ft_combine_steps_rr(int *ra, int *rb)
{
	int	joint;

	joint = 0;
	if (*ra >= *rb)
		joint = -*ra;
	else
		joint = -*rb;
	*ra += joint;
	*rb += joint;
	return (joint);
}

int	ft_combine_steps(int ra, int rb)
{
	int	steps;
	int	joint;

	steps = 0;
	joint = 0;
	if (ra > 0 && rb > 0)
		joint = ft_combine_steps_r(&ra, &rb);
	else if (ra < 0 && rb < 0)
		joint = ft_combine_steps_rr(&ra, &rb);
	steps = joint;
	if (ra != 0)
		steps += ft_abs(ra);
	if (rb != 0)
		steps += ft_abs(rb);
	return (steps);
}

void	ft_cheap_pb(t_meta **meta, t_stack *stack_a, t_stack *stack_b)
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
