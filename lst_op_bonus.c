/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lst_op_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mateo <mateo@student.42abudhabi.ae>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/21 14:28:52 by mateo             #+#    #+#             */
/*   Updated: 2024/02/22 19:31:40 by mateo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker_bonus.h"
#include <stdio.h>

t_stack	*ft_lstnew(int nbr)
{
	t_stack	*new;

	new = (t_stack *)malloc(sizeof(t_stack));
	if (new)
	{
		new->nbr = nbr;
		new->next = 0;
	}
	return (new);
}

void	ft_lstadd(t_stack **start, t_stack **end, t_stack *new)
{
	if (!new)
	{
		ft_lstfree(start, 1);
		return ;
	}
	if (!(*start))
	{
		*start = new;
		*end = new;
	}
	else
	{
		(*end)->next = new;
		(*end) = new;
	}
}

int	ft_lstfree(t_stack **start, int error)
{
	t_stack	*current;
	t_stack	*next;
	
	current = *start;
	if (current)
		next = current->next;
	while (current)
	{
		next = current->next;
		free(current);
		current = next;
	}
	*start = 0;
	if (error == 1)
		write(2, "Error\n", 6);
	return (0);
}
