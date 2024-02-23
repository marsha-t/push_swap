/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mateo <mateo@student.42abudhabi.ae>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/22 08:43:45 by mateo             #+#    #+#             */
/*   Updated: 2024/02/23 14:36:49 by mateo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker_bonus.h"
#include <stdio.h>

int	ft_do_and_check(char *op, t_stack **stack_a, t_stack **stack_b)
{
	while (op)
	{
		if (ft_do_op(stack_a, stack_b, op) == 1)
			return (1);
		free(op);
		op = get_next_line(0);
	}
	if (!ft_check_sorted(*stack_a) || *stack_b)
		write(1, "KO\n", 3);
	else
		write(1, "OK\n", 3);
	return (0);
}

int	main(int argc, char **argv)
{
	t_stack	*stack_a;
	t_stack	*stack_b;
	char	*op;

	if (argc == 1)
		return (0);
	stack_b = 0;
	stack_a = ft_st_a(argc, argv);
	if (!stack_a)
		return (ft_lstfree(&stack_a, 0));
	op = get_next_line(0);
	if (!op && ft_check_sorted(stack_a))
		write(1, "OK\n", 3);
	else if (!op && !ft_check_sorted(stack_a))
		write(1, "KO\n", 3);
	else
	{
		if (ft_do_and_check(op, &stack_a, &stack_b) == 1)
			return (0);
	}	
	ft_lstfree(&stack_a, 0);
	ft_lstfree(&stack_b, 0);
	return (0);
}
