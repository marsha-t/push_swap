/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_st_a.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mateo <mateo@student.42abudhabi.ae>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/21 14:28:24 by mateo             #+#    #+#             */
/*   Updated: 2024/02/22 10:30:59 by mateo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_stack	*ft_create_st_a(int argc, char **argv, t_meta **meta)
{
	t_stack	*start;
	t_stack	*end;
	t_stack	*new;
	int		i;

	start = 0;
	end = 0;
	i = 1;
	while (i < argc)
	{
		if (ft_checks(argv[i], &start, meta) == 1)
		{
			new = ft_minmax_lstnew(meta, i, ft_atoi(argv[i]));
			ft_lstadd(&start, &end, new, meta);
		}
		else
			return (0);
		if (!new)
			return (0);
		i++;
	}
	end->next = start;
	start->prev = end;
	return (start);
}
