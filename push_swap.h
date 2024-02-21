/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mateo <mateo@student.42abudhabi.ae>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/29 10:35:44 by mateo             #+#    #+#             */
/*   Updated: 2024/02/21 10:07:47 by mateo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H

# define PUSH_SWAP_H

# include <stdlib.h>
# include <unistd.h>
# include <limits.h>

typedef struct s_stack
{
	struct s_stack	*next;
	struct s_stack	*prev;
	int				nbr;
}	t_stack;

typedef struct s_meta
{
	int	argc;
	int	a_size;
	int	b_size;
	int	a_min;
	int	a_max;
	int	b_min;
	int	b_max;
	int	ra;
	int	rb;
	int	steps;
}	t_meta;

t_stack	*ft_lstnew(int nbr);
void	ft_lstadd_back(t_stack **start, t_stack **end, t_stack *new);
int		ft_lstfree(t_stack **start, t_meta **meta, int error, int meta_only);

#endif