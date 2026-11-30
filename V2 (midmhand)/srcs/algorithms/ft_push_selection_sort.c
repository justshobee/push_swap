/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_push_selection_sort.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: midmhand <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 16:36:42 by midmhand          #+#    #+#             */
/*   Updated: 2026/11/30 12:46:11 by midmhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_push_sort.h"

static void	ft_merge_stack(t_stack *from, t_stack *to, int *op)
{
	if (!from || !to)
		return ;
	while (from->head)
	{
		ft_pa(to, from, 0);
		*op += 1;
	}
}

static int	ft_min_pos(t_stack *st)
{
	int			small;
	int			i;
	int			pos;
	t_intnode	*n;

	if (!st || !st->head)
		return (0);
	small = st->head->num;
	pos = 0;
	i = 0;
	n = st->head;
	while (i < st->size)
	{
		if (n->num < small)
		{
			small = n->num;
			pos = i;
		}
		n = n->next;
		i++;
	}
	return (pos);
}

static void	ft_roleft(t_stack *st, int j, int *op)
{
	while (j > 0)
	{
		ft_ra(st, 0);
		*op += 1;
		j--;
	}
}

static void	ft_roright(t_stack *st, int j, int *op)
{
	j = st->size - j;
	while (j > 0)
	{
		ft_rra(st, 0);
		*op += 1;
		j--;
	}
}

t_op	*ft_push_selection_sort(t_stack *a, t_stack *b)
{
	t_op	*op;
	int		j;

	if (!a || !b)
		return (NULL);
	op = ft_op_init();
	if (!op)
		return (NULL);
	while (a->size > 0)
	{
		if (a->size == 2)
			ft_swap_last_two(a, &op->ra);
		if (ft_is_sorted(a))
			break ;
		j = ft_min_pos(a);
		if (j <= a->size / 2)
			ft_roleft(a, j, &op->ra);
		else
			ft_roright(a, j, &op->rra);
		ft_pb(a, b, 0);
		op->pb += 1;
	}
	return (ft_merge_stack(b, a, &op->pa), op);
}
