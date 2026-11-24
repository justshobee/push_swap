/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple_sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mochoubi <mochoubi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 08:19:00 by mochoubi          #+#    #+#             */
/*   Updated: 2026/11/24 09:06:51 by mochoubi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"



void    simple_sort(t_stack *a, t_stack *b, t_state *state)
{
	int	index;
	int	pos;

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
