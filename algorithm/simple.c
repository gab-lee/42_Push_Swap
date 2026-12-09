/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gabrlee <gabrlee@student.42singapore.sg    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 14:10:25 by jiechang          #+#    #+#             */
/*   Updated: 2026/11/27 21:13:56 by gabrlee          ###   ########.fr       */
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

static int	sort_three(t_stack **stack_a, t_stack **stack_b, t_lst_op **lst_op)
{
	int	top;
	int	mid;
	int	btm;
	int	res;

	res = 0;
	top = (int)(long)(*stack_a)->content;
	mid = (int)(long)(*stack_a)->next->content;
	btm = (int)(long)(*stack_a)->next->next->content;
	if (top > mid && top > btm)
		res = call_op("ra", stack_a, stack_b, lst_op);
	else if (mid > top && mid > btm)
		res = call_op("rra", stack_a, stack_b, lst_op);
	if (res == -1)
		return (-1);
	if ((int)(long)(*stack_a)->content > (int)(long)(*stack_a)->next->content)
		return (call_op("sa", stack_a, stack_b, lst_op));
	return (0);
}

static int	push_min(t_stack **stack_a, t_stack **stack_b, t_lst_op **lst_op)
{
	int		size;
	int		min_idx;
	int		cnt;
	char	*op;

	size = ft_lstsize(*stack_a);
	min_idx = find_min(*stack_a);
	op = "ra";
	cnt = min_idx;
	if (min_idx > size / 2)
	{
		op = "rra";
		cnt = size - min_idx;
	}
	while (cnt-- > 0)
	{
		if (call_op(op, stack_a, stack_b, lst_op) == -1)
			return (-1);
	}
	return (call_op("pb", stack_a, stack_b, lst_op));
}

int	simple(t_stack **stack_a, t_lst_op **lst_op)
{
	t_stack	*stack_b;
	int		res;

	stack_b = NULL;
	if (compute_disorder(stack_a) == 0)
		return (0);
	res = 0;
	while (res == 0 && ft_lstsize(*stack_a) > 3)
		res = push_min(stack_a, &stack_b, lst_op);
	if (res == 0 && ft_lstsize(*stack_a) == 3)
		res = sort_three(stack_a, &stack_b, lst_op);
	else if (res == 0)
		res = call_op("sa", stack_a, &stack_b, lst_op);
	while (res == 0 && stack_b)
		res = call_op("pa", stack_a, &stack_b, lst_op);
	ft_lstclear(&stack_b, del);
	return (res);
}
