/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mochoubi <mochoubi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 08:19:41 by mochoubi          #+#    #+#             */
/*   Updated: 2026/11/24 15:02:36 by mochoubi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	print_disorder(double disorder)
{
	int	x;

	x = (int)(disorder * 10000 + 0.5);
	ft_printf("[bench] disorder: %d.%d%d%%\n", x / 100, (x % 100) / 10, x % 10);
}

void	print_bench(double disorder, int strategy, t_state *st, int adp_choice)
{
	print_disorder(disorder);
	if (strategy == SIMPLE)
		ft_printf("[bench] strategy: Simple / O(n^2)\n");
	else if (strategy == MEDIUM)
		ft_printf("[bench] strategy: Medium / O(n√n)\n");
	else if (strategy == COMPLEX)
		ft_printf("[bench] strategy: Complex / O(nlogn)\n");
	else if (strategy == ADAPTIVE)
	{
		if (adp_choice == SIMPLE)
			ft_printf("[bench] strategy: Adaptive / O(n^2)\n");
		else if (adp_choice == MEDIUM)
			ft_printf("[bench] strategy: Adaptive / O(n√n)\n");
		else if (adp_choice == COMPLEX)
			ft_printf("[bench] strategy: Adaptive / O(nlogn)\n");
	}
	ft_printf("[bench] total_ops: %d\n", st->total);
	ft_printf("[bench] sa: %d sb: %d ss: %d pa: %d pb: %d\n",
		st->sa, st->sb, st->ss, st->pa, st->pb);
	ft_printf("[bench] ra: %d rb: %d rr: %d ", st->ra, st->rb, st->rr);
	ft_printf("rra: %d rrb: %d rrr: %d\n", st->rra, st->rrb, st->rrr);
}
