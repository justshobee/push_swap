/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium_sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mochoubi <mochoubi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 08:18:45 by mochoubi          #+#    #+#             */
/*   Updated: 2026/11/23 16:17:56 by mochoubi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	ft_sqrt(int n)
{
	int	i;

	i = 1;
	while (i <= n / i)
		i++;
	return (i - 1);
}

void	bring_to_top_b(t_stack *b, t_state *state, int pos)
{
	int	steps;

	if ((pos - 1) <= (b->size - pos + 1))
	{
		steps = pos - 1;
		while (steps--)
			rb(b, state);
	}
	else
	{
		steps = b->size - pos + 1;
		while (steps--)
			rrb(b, state);
	}
}


void	calc_chunk_range(int *start, int *end,int *chunk_index, int chunk_size)
{
	*start = (*chunk_index)++ * chunk_size;
	*end = *start + chunk_size - 1;
}

int	check_index(int index, int start, int end)
{
	return (index >= start && index <= end);
}

void	transfer_to_a(t_stack *a, t_stack *b, t_state *state)
{
	int	pos;
	int	index;

	index = b->size - 1;
	while (b->size)
	{
		pos = find_pos(b, index--);
		if (pos != 1)
			bring_to_top_b(b, state, pos);
		pa(a, b, state);
	}
}

void    medium_sort(t_stack *a, t_stack *b, t_state *state)
{
	int	chunk_index;
	int	chunk_size;
	int	index;
	int	start;
	int	end;

	chunk_index = 0;
	chunk_size = (a->size + ft_sqrt(a->size) - 1) / ft_sqrt(a->size);
	index = 0;
	calc_chunk_range(&start, &end, &chunk_index, chunk_size);
	while (a->size)
	{
		if (check_index(a->head->index, start, end))
		{
			pb(a, b, state);
			if (b->head->index < (start + (chunk_size / 2)))
				rb(b, state);
			index++;
		}
		else
			ra(a, state);
		if (index > end)
			calc_chunk_range(&start, &end, &chunk_index, chunk_size);
	}
	transfer_to_a(a, b , state);
}
