/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mateo <mateo@student.42abudhabi.ae>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/22 08:43:45 by mateo             #+#    #+#             */
/*   Updated: 2024/02/22 10:33:10 by mateo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stdio.h>

int	main(int argc, char **argv)
{
	t_stack	*stack_a;
	t_stack	*stack_b;
	char	*op;
	
	if (argc == 1)
		return (0);
	stack_a = ft_create_st_a(argc, argv, 0);
	if (!stack_a)
		return (ft_lstfree(&stack_a, 0, 1, 1));
	op = get_next_line(0);
	printf("%s\n", op);
	(void)stack_b;
	return (ft_lstfree(&stack_a, 0, 0, 0));
}