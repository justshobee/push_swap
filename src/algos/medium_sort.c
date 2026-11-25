/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium_sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mochoubi <mochoubi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 08:18:45 by mochoubi          #+#    #+#             */
/*   Updated: 2026/11/25 17:37:16 by mochoubi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	calc_chunk_range(int *start, int *end, int chunk_size, int init)
{
	if (init)
		*end = -1;
	*start = *end + 1;
	*end = *start + chunk_size - 1;
}

int	check_index(int index, int start, int end)
{
	return (index >= start && index <= end);
}

void	push_chunks(t_stack *a, t_stack *b, t_state *state, int chunk_size)
{
	int	index;
	int	start;
	int	end;

	index = 0;
	calc_chunk_range(&start, &end, chunk_size, 1);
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
			calc_chunk_range(&start, &end, chunk_size, 0);
	}
}

void	medium_sort(t_stack *a, t_stack *b, t_state *state)
{
	int	chunk_size;

	if (a->size <= 5)
	{
		sort_small(a, b, state);
		return ;
	}
	chunk_size = (a->size + ft_sqrt(a->size) - 1) / ft_sqrt(a->size);
	push_chunks(a, b, state, chunk_size);
	transfer_to_a(a, b, state);
}
