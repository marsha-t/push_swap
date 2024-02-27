/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_args.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mateo <mateo@student.42abudhabi.ae>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/21 14:28:24 by mateo             #+#    #+#             */
/*   Updated: 2024/02/27 15:01:15 by mateo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_stack	*ft_parse_direct(int argc, char **argv, t_meta **meta)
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

t_stack	*ft_parse_arrstr(char **argv, t_meta **meta)
{
	t_stack	*start;
	t_stack	*end;
	t_stack	*new;
	int		i;

	start = 0;
	end = 0;
	i = 0;
	while (argv[i])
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

t_stack	*ft_parse_str(char **argv, t_meta **meta)
{
	char	**split;
	t_stack	*stack_a;

	split = ft_split(argv[1], ' ');
	stack_a = ft_parse_arrstr(split, meta);
	return (stack_a);
}

t_stack	*ft_parse_args(int argc, char **argv, t_meta **meta)
{
	t_stack	*stack_a;

	if (argc == 2)
		stack_a = ft_parse_str(argv, meta);
	else
		stack_a = ft_parse_direct(argc, argv, meta);
	return (stack_a);
}
