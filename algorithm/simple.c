/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gabrlee <gabrlee@student.42singapore.sg    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 14:10:25 by jiechang          #+#    #+#             */
/*   Updated: 2026/11/27 21:12:36 by gabrlee          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	find_min(t_stack *stack)
{
	t_stack	*min_node;
	int		i;
	int		min_idx;

	i = 0;
	min_idx = 0;
	min_node = stack;
	while (stack)
	{
		if ((int)(long)stack->content < (int)(long)min_node->content)
		{
			min_node = stack;
			min_idx = i;
		}
		stack = stack->next;
		i++;
	}
	return (min_idx);
}

static int	chk_sorted(t_stack *stack)
{
	while (stack && stack->next)
	{
		if ((int)(long)stack->next->content < (int)(long)stack->content)
			return (0);
		stack = stack->next;
	}
	return (1);
}

static void	sort_three(t_stack **stack_a, t_stack **stack_b, t_lst_op **lst_op)
{
	int	top;
	int	mid;
	int	btm;

	top = (int)(long)(*stack_a)->content;
	mid = (int)(long)(*stack_a)->next->content;
	btm = (int)(long)(*stack_a)->next->next->content;
	if (top > mid && top > btm)
		call_op("ra", stack_a, stack_b, lst_op);
	else if (mid > top && mid > btm)
		call_op("rra", stack_a, stack_b, lst_op);
	if ((int)(long)(*stack_a)->content > (int)(long)(*stack_a)->next->content)
		call_op("sa", stack_a, stack_b, lst_op);
}

int	simple(t_stack **stack_a, t_lst_op **lst_op)
{
	t_stack	*stack_b_;
	t_stack	**stack_b;
	int		size;
	int		min_idx;

	stack_b_ = NULL;
	stack_b = &stack_b_;
	if (!*stack_a || !(*stack_a)->next || compute_disorder(stack_a) == 0)
		return (0);
	while (ft_lstsize(*stack_a) > 3)
	{
		size = ft_lstsize(*stack_a);
		min_idx = find_min(*stack_a);
		while (min_idx > 0 && min_idx < size)
		{
			if (min_idx <= size / 2 && min_idx--)
				call_op("ra", stack_a, stack_b, lst_op);
			else if (min_idx++)
				call_op("rra", stack_a, stack_b, lst_op);
		}
		call_op("pb", stack_a, stack_b, lst_op);
	}
	if (ft_lstsize(*stack_a) == 3)
		sort_three(stack_a, stack_b, lst_op);
	else
		call_op("sa", stack_a, stack_b, lst_op);
	while (*stack_b)
		call_op("pa", stack_a, stack_b, lst_op);
	return (0);
}
