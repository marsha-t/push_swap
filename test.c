#include <stdio.h>
#include "push_swap.h"
int	ft_lstfree(t_stack **start)	// oi: free circular linked list 
{
	t_stack *current;
	t_stack *next;

	current = *start;
	next = current->next;
	// while (current)
	while (next != *start)
	{
		printf("node: %d\n", current->nbr);
		free(current);
		next = current->next;
		current = next;
		// current->prev->next = 0;
	}
	return (0);
}
int	ft_check_sorted(t_stack *stack)
{
	t_stack	*current;
	
	current = stack;
	while (current->next != stack)
	{
		printf("node: %d, %d\n", current->nbr, current->next->nbr);
		if (current->nbr > current->next->nbr)
			return (0);
		current = current->next;
	}
	return (1);
}

int ft_strlen(char *str)
{
	int i;
	
	i = 0;
	while (str[i])
		i++;
	return (i);
}

void	ft_print_op(char *str, int n)
{
	int i;
	int len;

	len = ft_strlen(str);
	i = 0;
	while (i < n)
	{
		write(1, str, len);
		write(1, "\n", 1);
		i++;
	}
}
int	ft_rot_sort(t_stack *stack_a, int min, int argc)
// int	ft_rot_sort(t_stack *stack_a, t_meta *meta)
{
	int	i;
	t_stack	*current;
	
	i = 0;
	current = stack_a;
	
	while (1)
	{
		if (current->nbr == min)
			break;
		else
		{
			current = current->next;
			i++;
		}
	}
	if (ft_check_sorted(current) == 1)
	{
		printf("i: %d\n", i);
		if (i <= (argc / 2))
			ft_print_op("ra", i);		//oi: add on code to optimise to use rra
		else
			ft_print_op("rra", argc - i);
		return (1);
	}
	else
		return (0);
}


int	ft_min(t_stack *stack)
{
	int min;
	t_stack *current;
	
	current = stack;
	min = stack->nbr;
	current = current->next;
	while (current != stack)
	{
		if (current->nbr < min)
			min = current->nbr;
		current = current->next;
	}
	return (min);
}
int	ft_max(t_stack *stack)
{
	int max;
	t_stack *current;
	
	current = stack;
	max = stack->nbr;
	current = current->next;
	while (current != stack)
	{
		if (current->nbr > max)
			max = current->nbr;
		current = current->next;
	}
	return (max);
}
int main(void)
{
	t_stack *node1 = malloc(sizeof(t_stack));
	t_stack *node2 = malloc(sizeof(t_stack));
	t_stack *node3 = malloc(sizeof(t_stack));

	node1->nbr = 2;
	node2->nbr = 3;
	node3->nbr = 1;

	node1->next = node2;
	node2->next = node3;
	node3->next = node1;

	node1->prev = node3;
	node2->prev = node1;
	node3->prev = node2;
	
	printf("next: %d, %d, %d\n", node1->nbr, node1->next->nbr, node1->next->next->nbr);
	printf("prev: %d, %d, %d\n", node1->nbr, node1->prev->nbr, node1->prev->prev->nbr);

	// ft_lstfree(&node1);
	// printf("%d\n", ft_check_sorted(node1));
	// printf("%d\n", ft_rot_sort(node1, 1, 3));
	printf("%d\n", ft_min(node1));
	printf("%d\n", ft_max(node1));

}