/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gabrlee <gabrlee@student.42singapore.sg    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/31 16:13:26 by gabrlee           #+#    #+#             */
/*   Updated: 2026/11/22 08:45:26 by gabrlee          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	run(t_input *in);
static void	init_bench(t_bench *bench, t_input *in, t_stack **stack_a);

int	main(int argc, char **argv)
{
	t_input	in;
	int		res;

	if (argc < 2)
		return (0);
	ft_bzero(&in, sizeof(t_input));
	if (get_lst_and_strat(argv + 1, &in) == -1)
		return (handle_error());
	res = run(&in);
	free(in.lst);
	if (res == -1)
		return (handle_error());
	return (0);
}

static void	init_bench(t_bench *bench, t_input *in, t_stack **stack_a)
{
	ft_bzero(bench, sizeof(t_bench));
	bench->disorder = compute_disorder(stack_a);
	bench->strategy = "--adaptive";
	if (in->strat)
		bench->strategy = in->strat;
}

static int	run(t_input *in)
{
	t_stack		*stack_a;
	t_lst_op	*lst_op;
	t_bench		bench;
	int			res;

	if (check_valid_lst(in->lst, in->size) == -1)
		return (-1);
	stack_a = create_stack(in->lst, in->size);
	if (!stack_a)
		return (-1);
	lst_op = NULL;
	init_bench(&bench, in, &stack_a);
	if (in->strat)
		res = call_strategy(in->strat, &stack_a, &lst_op);
	else
		res = adaptive(&stack_a, &lst_op);
	if (res != -1)
		print_ops(lst_op);
	if (in->bench && res != -1)
		res = benchmark(&bench, lst_op);
	ft_lstclear(&stack_a, del);
	ft_lstclear(&lst_op, del);
	return (res);
}
