/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_push_sort_helper.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: midmhand <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 22:34:53 by midmhand          #+#    #+#             */
/*   Updated: 2026/11/19 15:20:36 by midmhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_push_sort.h"

t_op	*ft_op_init(void)
{
	t_op	*p;

	p = ft_calloc(1, sizeof(t_op));
	if (!p)
		return (NULL);
	return (p);
}

int	ft_is_sorted(t_stack *st)
{
	t_intnode	*node;

	if (!st || st->size < 2)
		return (1);
	node = st->head;
	while (node->next)
	{
		if (node->num > node->next->num)
			return (0);
		node = node->next;
	}
	return (1);
}
