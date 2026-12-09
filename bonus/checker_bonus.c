/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_bonus.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gabrlee <gabrlee@student.42singapore.sg    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/14 10:22:36 by gabrlee           #+#    #+#             */
/*   Updated: 2026/11/14 10:32:59 by gabrlee          ###   ########.sg       */
/*                                                                            */
/* ************************************************************************** */

#include "checker_bonus.h"

static void	print_result(t_stack *stack_a, t_stack *stack_b);
static int	run_checker(t_stack **stack_a, t_stack **stack_b);
static int	apply_op(char *op, t_stack **stack_a, t_stack **stack_b);
static int	is_valid_op(char *op);

int	main(int argc, char **argv)
{
	t_input	in;
	t_stack	*stack_a;
	t_stack	*stack_b;
	int		res;

	if (argc < 2)
		return (0);
	ft_bzero(&in, sizeof(t_input));
	if (get_lst_and_strat(argv + 1, &in) == -1
		|| check_valid_lst(in.lst, in.size) == -1)
		return (free(in.lst), handle_error());
	stack_a = create_stack(in.lst, in.size);
	free(in.lst);
	if (!stack_a)
		return (handle_error());
	stack_b = NULL;
	res = run_checker(&stack_a, &stack_b);
	if (res == -1)
		handle_error();
	else
		print_result(stack_a, stack_b);
	ft_lstclear(&stack_a, del);
	ft_lstclear(&stack_b, del);
	return (res == -1);
}

static int	run_checker(t_stack **stack_a, t_stack **stack_b)
{
	char	*line;
	char	*op;

	line = get_next_line(0);
	while (line)
	{
		op = ft_strtrim(line, "\n");
		free(line);
		if (!op || is_valid_op(op) == -1
			|| apply_op(op, stack_a, stack_b) == -1)
		{
			free(op);
			return (-1);
		}
		free(op);
		line = get_next_line(0);
	}
	return (0);
}

static int	apply_op(char *op, t_stack **stack_a, t_stack **stack_b)
{
	if (!ft_strncmp(op, "ss", 3))
		return (swap(stack_a, stack_b) | swap(stack_b, stack_a));
	return (do_op(op, stack_a, stack_b));
}

static void	print_result(t_stack *stack_a, t_stack *stack_b)
{
	int	sorted;

	sorted = (stack_b == NULL);
	while (sorted && stack_a && stack_a->next)
	{
		if ((int)(long)stack_a->content > (int)(long)stack_a->next->content)
			sorted = 0;
		stack_a = stack_a->next;
	}
	if (sorted)
		ft_dprintf(1, "OK\n");
	else
		ft_dprintf(1, "KO\n");
}

static int	is_valid_op(char *op)
{
	static char	*ops[11] = {"sa", "sb", "ss", "pa", "pb", "ra", "rb", "rr",
		"rra", "rrb", "rrr"};
	int			i;

	i = -1;
	while (++i < 11)
		if (!ft_strncmp(op, ops[i], 4))
			return (0);
	return (-1);
}
