/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mateo <mateo@student.42abudhabi.ae>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/29 10:35:44 by mateo             #+#    #+#             */
/*   Updated: 2024/02/20 09:07:41 by mateo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H

# define PUSH_SWAP_H

#include <stdlib.h>
#include <unistd.h>
#include <limits.h>

typedef struct s_stack
{
	struct s_stack	*next;
	struct s_stack	*prev;
	int				nbr;
	// int				index;
}	t_stack;


typedef struct s_meta
{
	int	argc;
	int a_size; 
	int b_size;
	int	a_min;
	int a_max;
	int	b_min;
	int	b_max;
	int ra;
	int rb;
	int steps;
}	t_meta;

#endif