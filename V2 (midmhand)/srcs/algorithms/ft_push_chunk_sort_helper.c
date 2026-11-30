/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_push_chunk_sort_helper.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: midmhand <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 21:50:02 by midmhand          #+#    #+#             */
/*   Updated: 2026/11/26 21:50:59 by midmhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_push_sort.h"

static int	ft_max_pos(t_stack *st)
{
	t_intnode	*n;
	int			max;
	int			pos;
	int			i;

	n = st->head;
	max = n->index;
	pos = 0;
	i = 0;
	while (n)
	{
		if (n->index > max)
		{
			max = n->index;
			pos = i;
		}
		n = n->next;
		i++;
	}
	return (pos);
}

static void	ft_max_to_top(t_stack *b, t_op *op)
{
	int	pos;

	pos = ft_max_pos(b);
	if (pos <= b->size / 2)
	{
		while (pos-- > 0)
		{
			ft_rb(b, 0);
			op->rb += 1;
		}
	}
	else
	{
		pos = b->size - pos;
		while (pos-- > 0)
		{
			ft_rrb(b, 0);
			op->rrb += 1;
		}
	}
}

void	ft_pull_back(t_stack *a, t_stack *b, t_op *op)
{
	while (b->size > 0)
	{
		ft_max_to_top(b, op);
		ft_pa(a, b, 0);
		op->pa += 1;
	}
}
