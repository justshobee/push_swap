/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_push_chunk_sort.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: midmhand <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 11:18:27 by midmhand          #+#    #+#             */
/*   Updated: 2026/11/29 17:29:12 by midmhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_push_sort.h"

static int	ft_chunk_size(int n)
{
	int	chunks;

	chunks = ft_sqrt(n) / 2;
	if (chunks < 1)
		chunks = 1;
	return (n / chunks);
}

static void	ft_push_chunks(t_stack *a, t_stack *b, t_op *op, int size)
{
	int	pushed;
	int	valid;

	pushed = 0;
	while (a->size > 0)
	{
		if (a->head->index < pushed + size)
		{
			valid = a->head->index < pushed;
			ft_pb(a, b, 0);
			op->pb += 1;
			if (valid && b->size > 1)
			{
				ft_rb(b, 0);
				op->rb += 1;
			}
			pushed++;
		}
		else
		{
			ft_ra(a, 0);
			op->ra += 1;
		}
	}
}

t_op	*ft_push_chunk_sort(t_stack *a, t_stack *b)
{
	t_op	*op;

	if (!a || !b)
		return (NULL);
	if (a->size < 6)
		return (ft_push_selection_sort(a, b));
	op = ft_op_init();
	if (!op)
		return (NULL);
	if (ft_is_sorted(a))
		return (op);
	ft_assign_index(a);
	ft_push_chunks(a, b, op, ft_chunk_size(a->size));
	ft_pull_back(a, b, op);
	return (op);
}
