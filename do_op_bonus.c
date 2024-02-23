/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   do_op_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mateo <mateo@student.42abudhabi.ae>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/22 15:29:59 by mateo             #+#    #+#             */
/*   Updated: 2024/02/23 09:44:12 by mateo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker_bonus.h"

int	ft_do_op(t_stack **stack_a, t_stack **stack_b, char *str)
{
	if (str[0] == 's' && str[1] == 'a' && str[2] == '\n')
		ft_do_s(stack_a);
	else if (str[0] == 's' && str[1] == 'b' && str[2] == '\n')
		ft_do_s(stack_b);
	else if (str[0] == 's' && str[1] == 's' && str[2] == '\n')
	{
		ft_do_s(stack_a);
		ft_do_s(stack_b);
	}
	else if (str[0] == 'p' && str[1] == 'a' && str[2] == '\n')
		ft_do_p(stack_b, stack_a);
	else if (str[0] == 'p' && str[1] == 'b' && str[2] == '\n')
		ft_do_p(stack_a, stack_b);
	else if (str[0] == 'r' && str[1] == 'a' && str[2] == '\n')
		ft_do_r(stack_a);
	else if (str[0] == 'r' && str[1] == 'b' && str[2] == '\n')
		ft_do_r(stack_b);
	else if (str[0] == 'r' && str[1] == 'r' && str[2] == '\n')
	{
		ft_do_r(stack_a);
		ft_do_r(stack_b);
	}
	else if (str[0] == 'r' && str[1] == 'r' && str[2] == 'a' && str[3] == '\n')
		ft_do_rr(stack_a);
	else if (str[0] == 'r' && str[1] == 'r' && str[2] == 'b' && str[3] == '\n')
		ft_do_rr(stack_b);
	else if (str[0] == 'r' && str[1] == 'r' && str[2] == 'r' && str[3] == '\n')
	{
		ft_do_rr(stack_a);
		ft_do_rr(stack_b);	
	}
	else
	{
		ft_lstfree(stack_a, 1);
		ft_lstfree(stack_b, 0);
		return (1);
	}
	return (0);
}