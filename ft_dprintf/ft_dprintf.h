/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_dprintf.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gabrlee <gabrlee@student.42singapore.sg    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/20 22:22:29 by gabrlee           #+#    #+#             */
/*   Updated: 2026/11/04 10:51:53 by gabrlee          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_DPRINTF_H
# define FT_DPRINTF_H

# include <stdarg.h>
# include <unistd.h>
# include <stdlib.h>
# include "libft.h"

# define CONVERSIONS "sdif%"

//types
typedef char	*(*t_handler)(va_list *args);

typedef struct s_out
{
	int	fd;
	int	count;
}	t_out;

int			ft_dprintf(int fd, const char *str, ...);
void		put_char(char c, t_out *out);
void		put_str(char *s, int len, t_out *out);

//handles
char		*handle_s(va_list *args);
char		*handle_d_or_i(va_list *args);
char		*handle_f(va_list *args);
char		*handle_percent(va_list *args);

//libft_safe (what libft does not cover)
char		*safe_call(char *str);

#endif