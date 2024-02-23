/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mateo <mateo@student.42abudhabi.ae>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/22 08:43:45 by mateo             #+#    #+#             */
/*   Updated: 2024/02/23 10:15:54 by mateo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker_bonus.h"
#include <stdio.h>

int	main(int argc, char **argv)
{
	t_stack	*stack_a;
	t_stack	*stack_b;
	char	*op;

	if (argc == 1)
		return (0);
	stack_b = 0; //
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
		while (op)
		{
			if (ft_do_op(&stack_a, &stack_b, op) == 1)
				return (0);
			free(op);
			op = get_next_line(0);
			// if (stack_a)
			// {
			// 	printf("a: first: %d\n", stack_a->nbr);
			// 	if (stack_a->next)
			// 	{
			// 		printf("a: second: %d\n", stack_a->next->nbr);
			// 		if (stack_a->next->next)
			// 		{
			// 			printf("a: third: %d\n", stack_a->next->next->nbr);
			// 			if (stack_a->next->next->next)
			// 			{
			// 				printf("a: fourth: %d\n", stack_a->next->next->next->nbr);
			// 			}
			// 		}	
			// 	}
			// }	
			// if (stack_b)
			// {
			// 	printf("b: first: %d\n", stack_b->nbr);
			// 	if (stack_b->next)
			// 	{
			// 		printf("b: second: %d\n", stack_b->next->nbr);
			// 		if (stack_b->next->next)
			// 		{
			// 			printf("b: third: %d\n", stack_b->next->next->nbr);
			// 			if (stack_b->next->next->next)
			// 			{
			// 				printf("b: fourth: %d\n", stack_b->next->next->next->nbr);
			// 			}
			// 		}	
			// 	}
			// }	
		}
		if (!ft_check_sorted(stack_a) || stack_b)
			write(1, "KO\n", 3);
		else
			write(1, "OK\n", 3);
	}
	ft_lstfree(&stack_a, 0);
	ft_lstfree(&stack_b, 0);
	return (0);
}