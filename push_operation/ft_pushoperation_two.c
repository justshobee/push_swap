/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_pushoperation_two.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: midmhand <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 23:27:06 by midmhand          #+#    #+#             */
/*   Updated: 2026/11/19 15:43:11 by midmhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_pushoperation.h"

void	ft_ra(t_stack *a)
{
	if (!a || a->size < 2)
		return ;
	ft_rotate(a);
	ft_putstr_fd("ra\n", 1);
}

void	ft_rb(t_stack *b)
{
	if (!b || b->size < 2)
		return ;
	ft_rotate(b);
	ft_putstr_fd("rb\n", 1);
}

void	ft_rr(t_stack *a, t_stack *b)
{
	if (!a || !b || a->size < 2 || b->size < 2)
		return ;
	ft_rotate(a);
	ft_rotate(b);
	ft_putstr_fd("rr\n", 1);
}

void	ft_rra(t_stack *a)
{
	if (!a || a->size < 2)
		return ;
	ft_reverse_rotate(a);
	ft_putstr_fd("rra\n", 1);
}

void	ft_rrb(t_stack *b)
{
	if (!b || b->size < 2)
		return ;
	ft_reverse_rotate(b);
	ft_putstr_fd("rrb\n", 1);
}
