/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_route.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: midmhand <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 17:35:55 by midmhand          #+#    #+#             */
/*   Updated: 2026/11/29 19:39:03 by midmhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_push_swap.h"

static void	ft_route_adaptive(t_stack *a, t_stack *b, t_sortopt *arg, t_op **op)
{
	if (arg->disorder < 0.2)
		*op = ft_push_selection_sort(a, b);
	else if (arg->disorder < 0.5)
		*op = ft_push_chunk_sort(a, b);
	else
		*op = ft_push_radix_sort(a, b);
}

void	ft_route(t_stack *a, t_stack *b, t_sortopt *arg)
{
	t_op	*oprtns;

	oprtns = NULL;
	if (!ft_is_sorted(a))
	{
		if (arg->srt_type == SIMPLE)
			oprtns = ft_push_selection_sort(a, b);
		if (arg->srt_type == MEDIUM)
			oprtns = ft_push_chunk_sort(a, b);
		if (arg->srt_type == COMPLEX)
			oprtns = ft_push_selection_sort(a, b);
		if (arg->srt_type == ADAPTIVE)
			ft_route_adaptive(a, b, arg, &oprtns);
	}
	if (!oprtns)
		oprtns = ft_op_init();
	if (arg->bench == BENCH)
		ft_bechmark(oprtns, arg->disorder, arg->srt_type);
	if (oprtns)
		free(oprtns);
}
