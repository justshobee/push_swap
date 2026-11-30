/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_push_sort_helper.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: midmhand <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 22:34:53 by midmhand          #+#    #+#             */
/*   Updated: 2026/11/30 12:44:19 by midmhand         ###   ########.fr       */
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

void	ft_assign_index(t_stack *st)
{
	t_intnode	*cur;
	t_intnode	*other;
	int			rank;

	if (!st)
		return ;
	cur = st->head;
	while (cur)
	{
		rank = 0;
		other = st->head;
		while (other)
		{
			if (other->num < cur->num)
				rank++;
			other = other->next;
		}
		cur->index = rank;
		cur = cur->next;
	}
}

void	ft_swap_last_two(t_stack *st, int *op)
{
	if (!st || st->size < 2)
		return ;
	if (st->head->num > st->head->next->num)
	{
		ft_ra(st, 0);
		*op += 1;
	}
	return ;
}
