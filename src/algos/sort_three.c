/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_three.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mochoubi <mochoubi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 16:57:12 by mochoubi          #+#    #+#             */
/*   Updated: 2026/11/25 17:36:26 by mochoubi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sort_three(t_stack *a, t_state *st)
{
	int	x;
	int	y;
	int	z;

	x = a->head->index;
	y = a->head->next->index;
	z = a->tail->index;
	if (x > y && y < z && x < z)
		sa(a, st);
	else if (x > y && y > z)
	{
		sa(a, st);
		rra(a, st);
	}
	else if (x > y && y < z && x > z)
		ra(a, st);
	else if (x < y && y > z && x < z)
	{
		sa(a, st);
		ra(a, st);
	}
	else if (x < y && y > z && x > z)
		rra(a, st);
}

int	pos_of_min(t_stack *s)
{
	t_node	*cur;
	int		pos;
	int		best;
	int		min;

	cur = s->head;
	pos = 0;
	best = 0;
	min = cur->index;
	while (cur)
	{
		if (cur->index < min)
		{
			min = cur->index;
			best = pos;
		}
		cur = cur->next;
		pos++;
	}
	return (best);
}

void	push_min_to_b(t_stack *a, t_stack *b, t_state *st)
{
	int	pos;

	pos = pos_of_min(a);
	if (pos <= a->size / 2)
	{
		while (pos--)
			ra(a, st);
	}
	else
	{
		pos = a->size - pos;
		while (pos--)
			rra(a, st);
	}
	pb(a, b, st);
}

void	sort_small(t_stack *a, t_stack *b, t_state *st)
{
	if (a->size == 2 && a->head->index > a->tail->index)
		sa(a, st);
	else if (a->size == 3)
		sort_three(a, st);
	else if (a->size > 3)
	{
		while (a->size > 3)
			push_min_to_b(a, b, st);
		sort_three(a, st);
		while (b->size)
			pa(a, b, st);
	}
}
