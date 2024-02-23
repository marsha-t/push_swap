/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_st_a_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mateo <mateo@student.42abudhabi.ae>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/22 14:57:24 by mateo             #+#    #+#             */
/*   Updated: 2024/02/22 15:19:12 by mateo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker_bonus.h"
#include <stdio.h>

t_stack	*ft_st_a(int argc, char **argv)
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
		if (ft_checks(argv[i], &start) == 1)
		{
			new = ft_lstnew((int) ft_atoi(argv[i]));
			ft_lstadd(&start, &end, new);
		}
		else
			return (0);
		if (!new)
			return (0);
		i++;
	}
	return (start);
}
