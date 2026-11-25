/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mochoubi <mochoubi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 08:19:41 by mochoubi          #+#    #+#             */
/*   Updated: 2026/11/25 11:30:45 by mochoubi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"



void	print_bench(double disorder, int strategy, t_state *st, int adp_choice)
{
	print_disorder(disorder);
	put_strategy(strategy, adp_choice);
	put_stat("[bench] total_ops: ", st->total);
	ft_putstr_fd("\n", 2);
	put_stat("[bench] sa: ", st->sa);
	put_stat(" sb: ", st->sb);
	put_stat(" ss: ", st->ss);
	put_stat(" pa: ", st->pa);
	put_stat(" pb: ", st->pb);
	ft_putstr_fd("\n", 2);
	put_stat("[bench] ra: ", st->ra);
	put_stat(" rb: ", st->rb);
	put_stat(" rr: ", st->rr);
	put_stat(" rra: ", st->rra);
	put_stat(" rrb: ", st->rrb);
	put_stat(" rrr: ", st->rrr);
	ft_putstr_fd("\n", 2);
}
