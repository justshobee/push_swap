/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_pushoperation_one.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: midmhand <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 23:27:06 by midmhand          #+#    #+#             */
/*   Updated: 2026/11/19 15:43:26 by midmhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_pushoperation.h"

void	ft_sa(t_stack *a)
{
	if (!a || !a->head || a->size < 2)
		return ;
	ft_swap_top(a);
	ft_putstr_fd("sa\n", 1);
}

void	ft_sb(t_stack *b)
{
	if (!b || !b->head || b->size < 2)
		return ;
	ft_swap_top(b);
	ft_putstr_fd("sb\n", 1);
}

void	ft_ss(t_stack *a, t_stack *b)
{
	if (!a || !b || a->size < 2 || b->size < 2)
		return ;
	ft_swap_top(a);
	ft_swap_top(b);
	ft_putstr_fd("ss\n", 1);
}

void	ft_pa(t_stack *a, t_stack *b)
{
	t_intnode	*node;

	if (!a || !b)
		return ;
	node = ft_pop_front(b);
	if (!node)
		return ;
	ft_push_front(a, node);
	ft_putstr_fd("pa\n", 1);
}

void	ft_pb(t_stack *a, t_stack *b)
{
	t_intnode	*node;

	if (!a || !b)
		return ;
	node = ft_pop_front(a);
	if (!node)
		return ;
	ft_push_front(b, node);
	ft_putstr_fd("pb\n", 1);
}
