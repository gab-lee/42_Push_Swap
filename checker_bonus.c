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

static int	is_sorted(t_stack *stack_a, t_stack *stack_b);
static int	run_checker(t_stack **stack_a, t_stack **stack_b, t_lst_op **lst_op);
static int	is_valid_op(char *op);

int	main(int argc, char **argv)
{
	t_stack		*stack_a;
	t_stack		*stack_b;
	t_lst_op	*lst_op;
	int			res;

	stack_a = NULL;
	stack_b = NULL;
	lst_op = NULL;
	if (argc == 1)
		return (0);
	stack_a = create_stack(*argv[1]);
	res = run_checker(&stack_a, &stack_b, &lst_op);
	if (res == -1)
		ft_printf("Error\n");
	else if (is_sorted(stack_a, stack_b) == 0)
		ft_printf("OK\n");
	else
		ft_printf("KO\n");
	ft_lstclear(&stack_a, del);
	ft_lstclear(&stack_b, del);
	ft_lstclear(&lst_op, del);
	if (res == -1)
		return (1);
	return (0);
}

static int	run_checker(t_stack **stack_a, t_stack **stack_b, t_lst_op **lst_op)
{
	char	*line;
	char	*op;

	line = get_next_line(0);
	while (line)
	{
		op = ft_strtrim(line, "\n");
		free(line);
		if (!op || is_valid_op(op) == -1)
		{
			free(op);
			return (-1);
		}
		if (call_op(op, stack_a, stack_b, lst_op) == -1)
			return (-1);
		line = get_next_line(0);
	}
	return (0);
}

static int	is_sorted(t_stack *stack_a, t_stack *stack_b)
{
	if (stack_b)
		return (-1);
	while (stack_a && stack_a->next)
	{
		if (*(int *)stack_a->content > *(int *)stack_a->next->content)
			return (-1);
		stack_a = stack_a->next;
	}
	return (0);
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
