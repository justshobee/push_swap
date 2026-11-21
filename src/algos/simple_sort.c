/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple_sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mochoubi <mochoubi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 08:19:00 by mochoubi          #+#    #+#             */
/*   Updated: 2026/11/21 12:11:37 by mochoubi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	find_pos(t_stack *a, int index)
{
	t_node	*tmp;
	int		pos;

	tmp = a->head;
	pos = 1;
	while (tmp)
	{
		if (tmp->index == index)
			return (pos);
		pos++;
		tmp = tmp->next;
	}
	return (pos);
}

void	do_operation(t_stack *a, t_state *state, int pos)
{
	int	mid;

	mid = a->size / 2;
	if (pos <= mid)
	{
		while (pos > 1)
		{
			ra(a, state);
			pos--;
		}
	}
	else if (pos > mid)
	{
		while (pos <= a->size)
		{
			rra(a, state);
			pos++;
		}
	}
}

void    simple_sort(t_stack *a, t_stack *b, t_state *state)
{
	int	index;
	int	pos;

	index = 0;
	while (a->size > 1)
	{
		pos = find_pos(a, index++);
		if (pos != 1)
			do_operation(a, state, pos);
		pb(a, b, state);
	}
	while (b->size)
		pa(a, b, state);
}
