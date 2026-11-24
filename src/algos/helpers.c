/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helpers.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mochoubi <mochoubi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 09:06:25 by mochoubi          #+#    #+#             */
/*   Updated: 2026/11/24 09:08:07 by mochoubi         ###   ########.fr       */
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
