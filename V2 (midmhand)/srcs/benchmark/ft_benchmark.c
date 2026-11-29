/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_benchmark.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: midmhand <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 18:05:47 by midmhand          #+#    #+#             */
/*   Updated: 2026/11/27 16:42:51 by midmhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_push_swap.h"

static void	ft_p_disorder(double dis)
{
	char	*s;

	s = ft_ftoa(dis * 100, 2);
	if (!s)
	{
		free(s);
		return ;
	}
	ft_putstr_fd("[bench] disorder:\t", 2);
	ft_putstr_fd(s, 2);
	ft_putstr_fd("%\n", 2);
	free(s);
}

static void	ft_p_strategy(int srt_type, double disorder)
{
	char	*s;

	if (srt_type == SIMPLE)
		s = "Simple \\ O(n²)";
	if (srt_type == MEDIUM)
		s = "Medium \\ O(n√n)";
	if (srt_type == COMPLEX)
		s = "Complex \\ O(n log n)";
	if (srt_type == ADAPTIVE)
	{
		if (disorder < 0.2)
			s = "Adaptive \\ O(n²)";
		else if (disorder < 0.5)
			s = "Adaptive \\ O(n√n)";
		else
			s = "Adaptive \\ O(n log n)";
	}
	ft_putstr_fd("[bench] strategy:\t", 2);
	ft_putstr_fd(s, 2);
	ft_putstr_fd("\n", 2);
}

static void	ft_p_total(t_op *op)
{
	int	total;

	total = op->sa + op->sb + op->ss
		+ op->pa + op->pb + op->ra
		+ op->rb + op->rr
		+ op->rra + op->rrb + op->rrr;
	ft_putstr_fd("[bench] total_ops:\t", 2);
	ft_putnbr_fd(total, 2);
	ft_putchar_fd('\n', 2);
}

static void	ft_p_ops(t_op *op)
{
	ft_putstr_fd("[bench] sa:\t", 2);
	ft_putnbr_fd(op->sa, 2);
	ft_putstr_fd("\tsb:\t", 2);
	ft_putnbr_fd(op->sb, 2);
	ft_putstr_fd("\tss:\t", 2);
	ft_putnbr_fd(op->ss, 2);
	ft_putstr_fd("\tpa:\t", 2);
	ft_putnbr_fd(op->pa, 2);
	ft_putstr_fd("\tpb:\t", 2);
	ft_putnbr_fd(op->pb, 2);
	ft_putstr_fd("\n[bench] ra:\t", 2);
	ft_putnbr_fd(op->ra, 2);
	ft_putstr_fd("\trb:\t", 2);
	ft_putnbr_fd(op->rb, 2);
	ft_putstr_fd("\trr:\t", 2);
	ft_putnbr_fd(op->rr, 2);
	ft_putstr_fd("\trra:\t", 2);
	ft_putnbr_fd(op->rra, 2);
	ft_putstr_fd("\trrb:\t", 2);
	ft_putnbr_fd(op->rrb, 2);
	ft_putstr_fd("\trrr:\t", 2);
	ft_putnbr_fd(op->rrr, 2);
	ft_putstr_fd("\n", 2);
}

void	ft_bechmark(t_op *op, double disorder, int srt_type)
{
	ft_p_disorder(disorder);
	ft_p_strategy(srt_type, disorder);
	ft_p_total(op);
	ft_p_ops(op);
}
