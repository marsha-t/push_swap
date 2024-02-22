/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checks.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mateo <mateo@student.42abudhabi.ae>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/22 10:30:03 by mateo             #+#    #+#             */
/*   Updated: 2024/02/22 10:30:08 by mateo            ###   ########.fr       */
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

int	ft_error_free(t_stack **start, t_meta **meta)
{
	if (!(*start))
		ft_lstfree(start, meta, 1, 1);
	else
		ft_lstfree(start, meta, 1, 0);
	return (0);
}

int	ft_checks(char *str, t_stack **start, t_meta **meta)
{
	long	n;

	n = ft_atoi(str);
	if (ft_isdigit(str) && (n >= INT_MIN && n <= INT_MAX)
		&& !ft_is_dup((int) n, *start))
		return (1);
	return (ft_error_free(start, meta));
}
