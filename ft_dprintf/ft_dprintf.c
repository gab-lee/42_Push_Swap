/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_dprintf.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gabrlee <gabrlee@student.42singapore.sg    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/20 22:22:32 by gabrlee           #+#    #+#             */
/*   Updated: 2026/11/27 22:18:03 by gabrlee          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_dprintf.h"

static int			call_mandatory(const char *str, int *i, t_out *out,
						va_list *args);
static t_handler	call_handle(char c);

int	ft_dprintf(int fd, const char *str, ...)
{
	t_out	out;
	int		res;
	int		i;
	va_list	args;

	i = -1;
	res = 0;
	out.fd = fd;
	out.count = 0;
	va_start(args, str);
	while (++i, str[i] || res == -1)
	{
		if (str[i] == '%')
			res = call_mandatory(str, &i, &out, &args);
		else
			put_char(str[i], &out);
		if (res == -1)
		{
			out.count = -1;
			break ;
		}
	}
	va_end(args);
	return (out.count);
}

static int	call_mandatory(const char *str, int *i, t_out *out, va_list *args)
{
	char		*formatted_str;
	t_handler	h;

	(*i)++;
	if (!ft_strchr(CONVERSIONS, str[*i]))
	{
		put_char(str[*i - 1], out);
		return (0);
	}
	h = call_handle(str[(*i)]);
	formatted_str = NULL;
	if (h)
		formatted_str = h(args);
	if (!formatted_str)
		return (-1);
	put_str(formatted_str, ft_strlen(safe_call(formatted_str)), out);
	free(formatted_str);
	return (0);
}

static t_handler	call_handle(char c)
{
	if (c == 's')
		return (handle_s);
	if (c == 'd' || c == 'i')
		return (handle_d_or_i);
	if (c == 'f')
		return (handle_f);
	if (c == '%')
		return (handle_percent);
	return (NULL);
}
