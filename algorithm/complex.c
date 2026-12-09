/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gabrlee <gabrlee@student.42singapore.sg    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/31 15:36:21 by gabrlee           #+#    #+#             */
/*   Updated: 2026/11/27 21:11:58 by gabrlee          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int		solve_complex(t_stack **stack_a, t_lst_op **lst_op,
					int bit_index);
static int		mv_zero_atob(t_stack **stack_a, t_stack **stack_b,
					t_lst_op **lst_op, int bit_index);
static int		mv_zero_btoa(t_stack **stack_a, t_stack **stack_b,
					t_lst_op **lst_op);
static int		get_bit_loop(t_stack **stack_a);

int	complex(t_stack **stack_a, t_lst_op **lst_op)
{
	t_stack	*ranks;
	int		i;
	int		bit_len;
	int		res;

	if (!*stack_a || !(*stack_a)->next || compute_disorder(stack_a) == 0)
		return (0);
	ranks = rank_stack(*stack_a);
	if (!ranks && *stack_a)
		return (-1);
	i = -1;
	res = 0;
	bit_len = get_bit_loop(&ranks);
	while (res != -1 && ++i < bit_len)
		res = solve_complex(&ranks, lst_op, i);
	if (res != -1)
		res = sort_stack_a(stack_a, lst_op);
	ft_lstclear(&ranks, del);
	return (res);
}

static int	get_bit_loop(t_stack **stack_a)
{
	t_stack			*cur;
	int				bit_len;

	cur = *stack_a;
	bit_len = 0;
	while (cur)
	{
		if ((int)(long)cur->content >> bit_len != 0)
		{
			bit_len++;
			continue ;
		}
		cur = cur->next;
	}
	return (bit_len);
}

static int	solve_complex(t_stack **stack_a, t_lst_op **lst_op, int bit_index)
{
	t_stack	*stack_b;

	stack_b = NULL;
	if (mv_zero_atob(stack_a, &stack_b, lst_op, bit_index) == -1)
	{
		ft_lstclear(&stack_b, del);
		return (-1);
	}
	if (mv_zero_btoa(stack_a, &stack_b, lst_op) == -1)
	{
		ft_lstclear(&stack_b, del);
		return (-1);
	}
	return (0);
}

static int	mv_zero_atob(t_stack **stack_a, t_stack **stack_b,
			t_lst_op **lst_op, int bit_index)
{
	int				i;
	int				stack_len;

	stack_len = ft_lstsize(*stack_a);
	i = -1;
	while (++i, i < stack_len)
	{
		if ((((int)(long)(*stack_a)->content) >> bit_index & 1) == 1)
		{
			if (call_op("ra", stack_a, stack_b, lst_op) == -1)
				return (-1);
			continue ;
		}
		if (call_op("pb", stack_a, stack_b, lst_op) == -1)
			return (-1);
	}
	return (0);
}

static int	mv_zero_btoa(t_stack **stack_a, t_stack **stack_b,
			t_lst_op **lst_op)
{
	int	i;
	int	stack_len;

	i = -1;
	stack_len = ft_lstsize(*stack_b);
	while (++i, i < stack_len)
	{
		if (call_op("pa", stack_a, stack_b, lst_op) == -1)
			return (-1);
	}
	return (0);
}
