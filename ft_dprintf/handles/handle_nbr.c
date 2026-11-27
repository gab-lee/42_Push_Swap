/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_nbr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gabrlee <gabrlee@student.42singapore.sg    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/20 23:06:03 by gabrlee           #+#    #+#             */
/*   Updated: 2026/10/21 22:34:35 by gabrlee          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_dprintf.h"

static char	*join_parts(char *sign, long cents);

char	*handle_d_or_i(va_list *args)
{
	int		d;
	char	*formatted_str;

	formatted_str = NULL;
	d = va_arg(*args, int);
	formatted_str = ft_itoa(d);
	if (!formatted_str)
		return (NULL);
	return (formatted_str);
}

char	*handle_f(va_list *args)
{
	double	f;
	char	*sign;

	f = va_arg(*args, double);
	sign = "";
	if (f < 0)
	{
		sign = "-";
		f = -f;
	}
	return (join_parts(sign, (long)(f * 100 + 0.5)));
}

static char	*join_parts(char *sign, long cents)
{
	char	decimals[4];
	char	*whole;
	char	*number;
	char	*formatted_str;

	decimals[0] = '.';
	decimals[1] = cents / 10 % 10 + '0';
	decimals[2] = cents % 10 + '0';
	decimals[3] = '\0';
	whole = ft_itoa((int)(cents / 100));
	if (!whole)
		return (NULL);
	number = ft_strjoin(whole, decimals);
	free(whole);
	if (!number)
		return (NULL);
	formatted_str = ft_strjoin(sign, number);
	free(number);
	return (formatted_str);
}

char	*handle_percent(va_list *args)
{
	char	*formatted_str;

	(void) args;
	formatted_str = NULL;
	formatted_str = ft_calloc(2, sizeof(char));
	if (!formatted_str)
		return (NULL);
	formatted_str[0] = '%';
	return (formatted_str);
}
