/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mateo <mateo@student.42abudhabi.ae>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/29 10:35:29 by mateo             #+#    #+#             */
/*   Updated: 2024/02/27 16:35:57 by mateo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stdio.h>

int	main(int argc, char **argv)
{
	t_stack	*stack_a;
	t_meta	*meta;
	t_stack	*stack_b;

	if (argc == 1)
		return (0);
	meta = ft_create_meta(argc);
	if (!meta)
		return (ft_lstfree(&stack_a, &meta, 1, 1));
	stack_a = ft_parse_args(argc, argv, &meta);
	if (!stack_a)
		return (0);
	while (!ft_rot_sort(stack_a, meta, 0) && meta->a_size > 3)
	{
		ft_not_rot_sort(&meta, &stack_a, &stack_b);
	}
	ft_final_sort(&meta, &stack_a, &stack_b);
	return (ft_lstfree(&stack_a, &meta, 0, 0));
}
