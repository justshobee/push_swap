/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_three.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mochoubi <mochoubi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 16:57:12 by mochoubi          #+#    #+#             */
/*   Updated: 2026/11/25 17:28:00 by mochoubi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sort_two(t_stack *a, t_state *st)
{
	if (a->size == 2)
	{
		sa(a, st);
		return ;
	}
}

void	sort_three(t_stack *a, t_state *st)
{
	int	x;
	int	y;
	int	z;

	sort_two(a, st);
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
