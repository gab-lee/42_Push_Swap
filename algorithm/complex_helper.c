/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_helper.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gabrlee <gabrlee@student.42singapore.sg    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 09:53:47 by gabrlee           #+#    #+#             */
/*   Updated: 2026/11/22 09:53:48 by gabrlee          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	count_smaller(t_stack *stack, t_stack *node);

t_stack	*rank_stack(t_stack *stack_a)
{
	t_stack	*ranks;
	t_stack	*node;
	t_stack	*cur;

	ranks = NULL;
	cur = stack_a;
	while (cur)
	{
		node = ft_lstnew((void *)(long)count_smaller(stack_a, cur));
		if (!node)
		{
			ft_lstclear(&ranks, del);
			return (NULL);
		}
		ft_lstadd_back(&ranks, node);
		cur = cur->next;
	}
	return (ranks);
}

static int	count_smaller(t_stack *stack, t_stack *node)
{
	int	cnt;

	cnt = 0;
	while (stack)
	{
		if ((int)(long)stack->content < (int)(long)node->content)
			cnt++;
		stack = stack->next;
	}
	return (cnt);
}

int	sort_stack_a(t_stack **stack_a, t_lst_op **lst_op)
{
	t_lst_op	*cur;
	t_stack		*stack_b;

	cur = *lst_op;
	stack_b = NULL;
	while (cur)
	{
		if (do_op((char *)cur->content, stack_a, &stack_b) == -1)
		{
			ft_lstclear(&stack_b, del);
			return (-1);
		}
		cur = cur->next;
	}
	ft_lstclear(&stack_b, del);
	return (0);
}
