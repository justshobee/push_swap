/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple_sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mochoubi <mochoubi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 08:19:00 by mochoubi          #+#    #+#             */
/*   Updated: 2026/11/25 17:37:09 by mochoubi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	bring_to_top_a(t_stack *a, t_state *state, int pos)
{
	int	steps;

	if ((pos - 1) <= (a->size - pos + 1))
	{
		steps = pos - 1;
		while (steps--)
			ra(a, state);
	}
	else
	{
		steps = a->size - pos + 1;
		while (steps--)
			rra(a, state);
	}
}

void	simple_sort(t_stack *a, t_stack *b, t_state *state)
{
	int	index;
	int	pos;

	if (a->size <= 5)
	{
		sort_small(a, b, state);
		return ;
	}
	index = 0;
	while (a->size > 1)
	{
		pos = find_pos(a, index++);
		if (pos != 1)
			bring_to_top_a(a, state, pos);
		pb(a, b, state);
	}
	while (b->size)
		pa(a, b, state);
}
