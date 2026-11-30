/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_push_radix_sort.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: midmhand <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/21 20:09:17 by midmhand          #+#    #+#             */
/*   Updated: 2026/11/30 12:45:12 by midmhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_push_sort.h"

static void	ft_radix_step(t_stack *a, t_stack *b, int exp, t_op *op)
{
	if ((a->head->index / exp) % 2 == 0)
	{
		ft_pb(a, b, 0);
		op->pb += 1;
	}
	else if (a->size > 1)
	{
		ft_ra(a, 0);
		op->ra += 1;
	}
}

static void	ft_radix_pass(t_stack *a, t_stack *b, int exp, t_op *op)
{
	int	n;

	n = a->size;
	while (n > 0)
	{
		if (a->size == 2)
		{
			ft_swap_last_two(a, &op->ra);
			break ;
		}
		ft_radix_step(a, b, exp, op);
		n--;
	}
	while (b->size > 0)
	{
		ft_pa(a, b, 0);
		op->pa += 1;
	}
}

t_op	*ft_push_radix_sort(t_stack *a, t_stack *b)
{
	t_op	*op;
	int		exp;

	if (!a || !b)
		return (NULL);
	if (a->size < 6)
		return (ft_push_selection_sort(a, b));
	op = ft_op_init();
	if (!op)
		return (NULL);
	ft_assign_index(a);
	exp = 1;
	while (exp <= a->size - 1 && !ft_is_sorted(a))
	{
		ft_radix_pass(a, b, exp, op);
		exp *= 2;
	}
	return (op);
}
