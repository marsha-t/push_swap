/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   do_cheap_pb.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mateo <mateo@student.42abudhabi.ae>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/22 05:28:01 by mateo             #+#    #+#             */
/*   Updated: 2024/02/22 06:27:21 by mateo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	ft_do_cheap_pb_rr(t_meta **meta, t_stack **stack_a, t_stack **stack_b)
{
	int	joint;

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

void	ft_do_cheap_pb_rrr(t_meta **meta, t_stack **stack_a, t_stack **stack_b)
{
	int	joint;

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

void	ft_do_cheap_pb_ra(t_meta **meta, t_stack **stack_a)
{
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
}

void	ft_do_cheap_pb_rb(t_meta **meta, t_stack **stack_b)
{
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
}

void	ft_do_cheap_pb(t_meta **meta, t_stack **stack_a, t_stack **stack_b)
{
	if ((*meta)->ra >= 0 && (*meta)->rb >= 0)
		ft_do_cheap_pb_rr(meta, stack_a, stack_b);
	else if ((*meta)->ra < 0 && (*meta)->rb < 0)
		ft_do_cheap_pb_rrr(meta, stack_a, stack_b);
	ft_do_cheap_pb_ra(meta, stack_a);
	ft_do_cheap_pb_rb(meta, stack_b);
	ft_do_pb(meta, stack_a, stack_b);
	ft_print_op("pb", 1);
	(*meta)->steps = INT_MAX;
}
