/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_args_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mateo <mateo@student.42abudhabi.ae>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/27 16:59:48 by mateo             #+#    #+#             */
/*   Updated: 2024/02/27 17:24:08 by mateo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker_bonus.h"

t_stack	*ft_parse_direct(int argc, char **argv)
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

t_stack	*ft_parse_arrstr(char **argv)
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

void	ft_free_arrstr(char **argv)
{
	int	i;

	i = 0;
	while (argv[i])
	{
		free(argv[i]);
		i++;
	}
	free(argv);
}

t_stack	*ft_parse_str(char **argv)
{
	char	**split;
	t_stack	*stack_a;

	split = ft_split(argv[1], ' ');
	if (split[0] == 0)
	{
		write(2, "Error\n", 6);
		free(split);
		return (0);
	}
	stack_a = ft_parse_arrstr(split);
	ft_free_arrstr(split);
	return (stack_a);
}

t_stack	*ft_parse_args(int argc, char **argv)
{
	t_stack	*stack_a;

	if (argc == 2)
		stack_a = ft_parse_str(argv);
	else
		stack_a = ft_parse_direct(argc, argv);
	return (stack_a);
}
