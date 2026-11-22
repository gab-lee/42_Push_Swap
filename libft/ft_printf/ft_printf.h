/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gabrlee <gabrlee@student.42singapore.sg    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/20 22:22:29 by gabrlee           #+#    #+#             */
/*   Updated: 2026/11/04 10:51:53 by gabrlee          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <unistd.h>
# include <stdlib.h>
# include "libft.h"

# define CONVERSIONS "cspdiuxX%"
# define HEXADECIMAL "0123456789abcdef"
# define BONUS 0

//types
typedef char	*(*t_handler)(va_list *args);
typedef struct s_out
{
	int	fd;
	int	bytes;
}	t_out;

int			ft_printf(const char *str, ...);
int			ft_dprintf(int fd, const char *str, ...);
void		put_char(char c, t_out *out);
void		put_str(char *s, int len, t_out *out);

//calls
int			call_mandatory(const char *str, int *i, t_out *out,
				va_list *args);

//handles
char		*handle_c(va_list *args);
char		*handle_s(va_list *args);
char		*handle_p(va_list *args);
char		*handle_d_or_i(va_list *args);
char		*handle_u(va_list *args);
char		*handle_x(va_list *args);
char		*handle_upper_x(va_list *args);
char		*handle_percent(va_list *args);
t_handler	call_handle(char c);

//libft_safe (what libft does not cover)
char		*ft_strcat_char(char *str, char c);
char		*get_hexadecimal(unsigned long x, int upper);
char		*safe_call(char *str);
int			str_shrink(char **str, size_t n);

#endif