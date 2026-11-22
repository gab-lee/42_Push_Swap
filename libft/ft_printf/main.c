/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gabrlee <gabrlee@student.42singapore.sg    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/20 22:22:35 by gabrlee           #+#    #+#             */
/*   Updated: 2026/11/01 11:02:04 by gabrlee          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"
#include "stdio.h"

int main (void)
{
	int		bytes_written = 0;
	char	str[] = "hello, I am %10d years old\n";
	
	bytes_written = ft_printf(str, 7);
	printf("\nbytes written:%d \n", bytes_written);
	printf(str, 7);
	return (1);
}