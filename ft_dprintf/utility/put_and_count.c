/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   put_and_count.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gabrlee <gabrlee@student.42singapore.sg    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/20 23:05:36 by gabrlee           #+#    #+#             */
/*   Updated: 2026/11/04 10:51:53 by gabrlee          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_dprintf.h"

void	put_char(char c, t_out *out)
{
	write(out->fd, &c, 1);
	out->count++;
}

void	put_str(char *s, int len, t_out *out)
{
	int	i;

	i = -1;
	while (++i < len)
		put_char(s[i], out);
}
