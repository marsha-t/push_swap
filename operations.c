/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operations.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mateo <mateo@student.42abudhabi.ae>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/21 14:31:19 by mateo             #+#    #+#             */
/*   Updated: 2024/02/22 05:29:38 by mateo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	ft_do_sa(t_stack **stack)
{
	int	temp;

	temp = (*stack)->nbr;
	(*stack)->nbr = (*stack)->next->nbr;
	(*stack)->next->nbr = temp;
}

void	ft_do_r(t_stack **stack, int n)
{
	while (n--)
		*stack = (*stack)->next;
}

void	ft_do_rr(t_stack **stack, int n)
{
	while (n--)
		*stack = (*stack)->prev;
}

void	ft_print_op(char *str, int n)
{
	int	i;
	int	len;

	len = ft_strlen(str);
	i = 0;
	while (i < n)
	{
		write(1, str, len);
		write(1, "\n", 1);
		i++;
	}
}
