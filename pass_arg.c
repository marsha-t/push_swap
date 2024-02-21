/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pass_arg.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mateo <mateo@student.42abudhabi.ae>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/21 14:28:24 by mateo             #+#    #+#             */
/*   Updated: 2024/02/21 14:29:53 by mateo            ###   ########.fr       */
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

long	ft_atoi(const char *str)
{
	long long	r;
	long long	x;
	int			s;

	s = 1;
	r = 0;
	while ((*str == 32) || (*str >= 9 && *str <= 13))
		str++;
	while ((*str == '-') || (*str == '+'))
	{
		if (*str == '-')
			s *= -1;
		str++;
	}
	while ((*str >= '0') && (*str <= '9'))
	{
		x = r;
		r = r * 10 + (*str - '0') * s;
		str++;
		if ((r > x) && (s < 0))
			return (0);
		if ((r < x) && (s > 0))
			return (-1);
	}
	return (r);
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
		if (ft_isdigit(argv[i]) && (n >= INT_MIN && n <= INT_MAX) \
		&& !ft_is_dup((int) n, start))
		{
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
			if (!new)
				return (0);
			ft_lstadd_back(&start, &end, new);
		}
		else
			return (0);
		i++;
	}
	end->next = start;
	start->prev = end;
	return (start);
}