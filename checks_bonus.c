/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checks_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mateo <mateo@student.42abudhabi.ae>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/22 10:30:03 by mateo             #+#    #+#             */
/*   Updated: 2024/02/22 15:08:26 by mateo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker_bonus.h"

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

int	ft_checks(char *str, t_stack **start)
{
	long	n;

	n = ft_atoi(str);
	if (ft_isdigit(str) && (n >= INT_MIN && n <= INT_MAX)
		&& !ft_is_dup((int) n, *start))
		return (1);
	ft_lstfree(start, 1);
	return (0);
}
