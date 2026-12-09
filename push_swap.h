/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gabrlee <gabrlee@student.42singapore.sg    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 23:00:00 by gabrlee           #+#    #+#             */
/*   Updated: 2026/11/27 22:17:05 by gabrlee          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <unistd.h>
# include <stdlib.h>
# include <limits.h>
# include "libft.h"
# include "ft_dprintf.h"

typedef t_list	t_stack;
typedef t_list	t_lst_op;
typedef struct s_input
{
	int		*lst;
	int		size;
	char	*strat;
	int		bench;
}	t_input;

typedef struct s_bench
{
	double	disorder;
	char	*strategy;
	char	*complexity;
	int		total_ops;
	int		sa;
	int		sb;
	int		ss;
	int		pa;
	int		pb;
	int		ra;
	int		rb;
	int		rr;
	int		rra;
	int		rrb;
	int		rrr;
}	t_bench;

/* Ops */
int		do_op(char *op, t_stack **stack_a, t_stack **stack_b);
int		swap(t_stack **stack_a, t_stack **stack_b);
int		push(t_stack **stack_a, t_stack **stack_b);
int		rotate(t_stack **stack_a, t_stack **stack_b);
int		r_rotate(t_stack **stack_a, t_stack **stack_b);

/* Algorithms */
int		simple(t_stack **stack_a, t_lst_op **lst_op);
int		medium(t_stack **stack_a, t_lst_op **ops);
int		complex(t_stack **stack_a, t_lst_op **lst_op);
int		adaptive(t_stack **stack_a, t_lst_op **lst_op);
t_stack	*rank_stack(t_stack *stack_a);
int		sort_stack_a(t_stack **stack_a, t_lst_op **lst_op);

/* Utility */
int		handle_error(void);
int		get_lst_and_strat(char **argv, t_input *in);
int		check_valid_lst(int *lst, int size);
t_stack	*create_stack(int *lst, int size);
int		call_op(char *op, t_stack **stack_a, t_stack **stack_b,
			t_lst_op **lst_op);
int		call_strategy(char *strategy, t_stack **stack_a,
			t_lst_op **lst_op);
int		benchmark(t_bench *bench, t_lst_op *lst_op);
double	compute_disorder(t_stack **stack_a);
void	print_ops(t_lst_op *lst_op);
void	del(void *content);
void	free_split(char **tokens);

#endif
