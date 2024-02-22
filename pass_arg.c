/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pass_arg.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mateo <mateo@student.42abudhabi.ae>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/21 14:28:24 by mateo             #+#    #+#             */
/*   Updated: 2024/02/22 06:32:42 by mateo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	ft_isdigit(char *str)
{
	int	i;

	i = 0;
	if (str[i] == '-')
		i++;
	while (str[i])
	{
		if ((str[i] >= '0') && (str[i] <= '9'))
			i++;
		else
			return (0);
	}
	if (i == 0)
		return (0);
	if (i == 1 && str[0] == '-')
		return (0);
	if (i > 11)
		return (0);
	return (1);
}

int	ft_is_dup(int n, t_stack *start)
{
	while (start)
	{
		if (start->nbr == n)
			return (1);
		start = start->next;
	}
	return (0);
}

t_stack	*ft_minmax_lstnew(t_meta **meta, int i, long n)
{
	t_stack	*new;

	if (i == 1)
	{
		(*meta)->a_min = n;
		(*meta)->a_max = n;
	}
	if (i > 1 && (n > (*meta)->a_max))
		(*meta)->a_max = n;
	if (i > 1 && (n < (*meta)->a_min))
		(*meta)->a_min = n;
	new = ft_lstnew((int) n);
	return (new);
}

int	ft_checks(char *str, long n, t_stack *start)
{
	if (ft_isdigit(str) && (n >= INT_MIN && n <= INT_MAX)
		&& !ft_is_dup((int) n, start))
		return (1);
	return (0);
}

t_stack	*ft_create_st_a(int argc, char **argv, t_meta **meta)
{
	t_stack	*start;
	t_stack	*end;
	t_stack	*new;
	int		i;
	long	n;

	start = 0;
	end = 0;
	i = 1;
	while (i < argc)
	{
		n = ft_atoi(argv[i]);
		if (ft_checks(argv[i], n, start) == 1)
		{
			new = ft_minmax_lstnew(meta, i, n);
			ft_lstadd_back(&start, &end, new);
		}
		else if (ft_checks(argv[i], n, start) == 0 || !new)
			return (0);
		i++;
	}
	end->next = start;
	start->prev = end;
	return (start);
}
