/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lst_op.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mateo <mateo@student.42abudhabi.ae>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/21 14:28:52 by mateo             #+#    #+#             */
/*   Updated: 2024/02/21 12:21:54 by mateo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_stack	*ft_lstnew(int nbr)
{
	t_stack	*new;

	new = (t_stack *)malloc(sizeof(t_stack));
	if (new)
	{
		new->nbr = nbr;
		new->next = 0;
		new->prev = 0;
	}
	return (new);
}

void	ft_lstadd_back(t_stack **start, t_stack **end, t_stack *new)
{
	if (!new)
		return ;
	if (!(*start))
	{
		*start = new;
		*end = new;
	}
	else
	{
		(*end)->next = new;
		new->prev = (*end);
		(*end) = new;
	}
}

int	ft_lstfree(t_stack **start, t_meta **meta, int error, int meta_only)
{
	t_stack	*current;
	t_stack	*next;

	if (meta_only == 0)
	{
		current = *start;
		next = current->next;
		while (next != *start)
		{
			next = current->next;
			free(current);
			current = next;
		}
	}
	free(*meta);
	meta = 0;
	if (error == 1)
		write(2, "Error\n", 6);
	return (0);
}
