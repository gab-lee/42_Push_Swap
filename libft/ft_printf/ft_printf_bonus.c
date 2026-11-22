/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gabrlee <gabrlee@student.42singapore.sg    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/20 22:22:32 by gabrlee           #+#    #+#             */
/*   Updated: 2026/11/04 10:51:53 by gabrlee          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

static int	print_fmt(int fd, const char *str, va_list *args)
{
	t_out	out;
	int		res;
	int		i;

	i = -1;
	res = 0;
	out.fd = fd;
	out.bytes = 0;
	while (++i, str[i] || res == -1)
	{
		if (str[i] == '%')
			res = call_bonus(str, &i, &out, args);
		else
			put_char(str[i], &out);
		if (res == -1)
		{
			out.bytes = -1;
			break ;
		}
	}
	return (out.bytes);
}

int	ft_printf(const char *str, ...)
{
	va_list	args;
	int		res;

	va_start(args, str);
	res = print_fmt(1, str, &args);
	va_end(args);
	return (res);
}

int	ft_dprintf(int fd, const char *str, ...)
{
	va_list	args;
	int		res;

	va_start(args, str);
	res = print_fmt(fd, str, &args);
	va_end(args);
	return (res);
}
