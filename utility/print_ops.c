/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_ops.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gabrlee <gabrlee@student.42singapore.sg    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 09:49:30 by gabrlee           #+#    #+#             */
/*   Updated: 2026/11/09 09:49:31 by gabrlee          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	print_ops(t_lst_op *lst_op)
{
	while (lst_op)
	{
		ft_dprintf(1, "%s\n", (char *)lst_op->content);
		lst_op = lst_op->next;
	}
}
