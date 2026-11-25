/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_sort.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mochoubi <mochoubi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 08:18:31 by mochoubi          #+#    #+#             */
/*   Updated: 2026/11/25 17:37:20 by mochoubi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	calc_n_bits(int max_index)
{
	int	counter;

	counter = 0;
	while (max_index)
	{
		max_index = max_index / 2;
		counter++;
	}
	return (counter);
}

void	look_right_most_bit(t_stack *a, t_stack *b, t_state *state, int bit)
{
	int	i;
	int	size;
	int	right_bit;

	i = 0;
	size = a->size;
	while (i < size)
	{
		right_bit = a->head->index & (1 << bit);
		if (right_bit == 0)
			pb(a, b, state);
		else
			ra(a, state);
		i++;
	}
}

void	push_element_a(t_stack *a, t_stack *b, t_state *state)
{
	while (b->size)
		pa(a, b, state);
}

void	complex_sort(t_stack *a, t_stack *b, t_state *state)
{
	int	i;
	int	size;

	if (a->size <= 5)
	{
		sort_small(a, b, state);
		return ;
	}
	i = 0;
	size = calc_n_bits(a->size - 1);
	while (i < size)
	{
		if (is_sorted(a))
			break ;
		look_right_most_bit(a, b, state, i);
		push_element_a(a, b, state);
		i++;
	}
}
