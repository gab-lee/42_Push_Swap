/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_stack.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gabrlee <gabrlee@student.42singapore.sg    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/07 12:15:20 by gabrlee           #+#    #+#             */
/*   Updated: 2026/11/07 12:25:31 by gabrlee          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_stack	*create_stack(int *lst, int size)
{
	int		i;
	t_stack	*head;
	t_stack	*cur;
	t_stack	*node;

	head = NULL;
	i = -1;
	while (++i < size)
	{
		node = ft_lstnew((void *)(long)lst[i]);
		if (!node)
		{
			ft_lstclear(&head, del);
			return (NULL);
		}
		if (!head)
			head = node;
		else
			cur->next = node;
		cur = node;
	}
	return (head);
}
