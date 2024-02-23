/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operations_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mateo <mateo@student.42abudhabi.ae>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/21 14:31:19 by mateo             #+#    #+#             */
/*   Updated: 2024/02/23 10:15:32 by mateo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker_bonus.h"
#include <stdio.h>

void	ft_do_s(t_stack **stack)
{
	int	temp;
	
	if (!(*stack) || !((*stack)->next))
		return ;
	temp = (*stack)->nbr;
	(*stack)->nbr = (*stack)->next->nbr;
	(*stack)->next->nbr = temp;
}

void	ft_do_p(t_stack **src, t_stack **dest)
{
	t_stack	*temp;
	
	if (!(*src))
		return ;
	temp = *src;
	if ((*src)->next)
		*src = (*src)->next;
	else
		*src = 0;
	temp->next = *dest;
	*dest = temp;
}

void	ft_do_r(t_stack **stack)
{
	t_stack	*temp;
	t_stack	*current;

	if (!(*stack))
		return ;
	temp = *stack;
	current = *stack;
	while (current->next)
		current = current->next;
	if (current != *stack)
		current->next = temp;
	if ((*stack)->next) 
		*stack = (*stack)->next;
	temp->next = 0;
}

void	ft_do_rr(t_stack **stack)
{
	t_stack *temp;
	t_stack	*current;

	if (!(*stack))
		return ;
	temp = *stack;
	current = *stack;
	if (current->next)
		current = current->next;
	while (current->next)
	{
		temp = temp->next;
		current = current->next;
	}
	temp->next = 0;
	temp = current;
	if (temp != *stack)
		temp->next = *stack;
	*stack = temp;
}
