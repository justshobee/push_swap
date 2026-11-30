/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium_sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mochoubi <mochoubi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 08:18:45 by mochoubi          #+#    #+#             */
/*   Updated: 2026/11/30 16:17:54 by mochoubi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	ft_chunk_size(int n)
{
	int	chunks;

	chunks = ft_sqrt(n) / 2;
	if (chunks < 1)
		chunks = 1;
	return (n / chunks);
}

void	ft_push_chunks(t_stack *a, t_stack *b, t_state *state, int size)
{
	int	pushed;
	int	valid;

	pushed = 0;
	while (a->size > 0)
	{
		if (a->head->index < pushed + size)
		{
			valid = a->head->index < pushed;
			pb(a, b, state);
			if (valid && b->size > 1)
				rb(b, state);
			pushed++;
		}
		else
			ra(a, state);
	}
}

void	medium_sort(t_stack *a, t_stack *b, t_state *state)
{
	if (a->size <= 5)
	{
		sort_small(a, b, state);
		return ;
	}
	ft_push_chunks(a, b, state, ft_chunk_size(a->size));
	transfer_to_a(a, b, state);
}
