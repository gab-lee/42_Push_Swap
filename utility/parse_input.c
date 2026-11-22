/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_input.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gabrlee <gabrlee@student.42singapore.sg    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 08:50:00 by gabrlee           #+#    #+#             */
/*   Updated: 2026/11/22 08:50:00 by gabrlee          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	is_strat(char *s);
static int	parse_int(char *s, int *out);
static int	fill_lst(char **argv, t_input *in);

int	get_lst_and_strat(char **argv, t_input *in)
{
	int	i;

	i = -1;
	while (argv[++i])
	{
		if (is_strat(argv[i]))
			in->strat = argv[i];
		else if (!ft_strncmp(argv[i], "--bench", 8))
			in->bench = 1;
		else
			return (fill_lst(&argv[i], in));
	}
	return (-1);
}

static int	fill_lst(char **argv, t_input *in)
{
	int	i;
	int	val;

	in->size = 0;
	while (argv[in->size])
		in->size++;
	in->lst = malloc(sizeof(int) * in->size);
	if (!in->lst)
		return (-1);
	i = -1;
	while (argv[++i])
	{
		if (parse_int(argv[i], &val) == -1)
		{
			free(in->lst);
			in->lst = NULL;
			return (-1);
		}
		in->lst[i] = val;
	}
	return (0);
}

static int	parse_int(char *s, int *out)
{
	int		i;
	int		sign;
	long	n;

	i = -1;
	sign = 1;
	n = 0;
	if (s[0] == '+' || s[0] == '-')
		i++;
	if (s[0] == '-')
		sign = -1;
	if (!s[i + 1])
		return (-1);
	while (s[++i])
	{
		if (!ft_isdigit(s[i]))
			return (-1);
		n = n * 10 + (s[i] - '0');
		if (n * sign > INT_MAX || n * sign < INT_MIN)
			return (-1);
	}
	*out = (int)(n * sign);
	return (0);
}

static int	is_strat(char *s)
{
	return (!ft_strncmp(s, "--simple", 9)
		|| !ft_strncmp(s, "--medium", 9)
		|| !ft_strncmp(s, "--complex", 10)
		|| !ft_strncmp(s, "--adaptive", 11));
}
