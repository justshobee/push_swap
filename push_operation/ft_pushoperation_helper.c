/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_pushoperation_helper.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: midmhand <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 22:12:56 by midmhand          #+#    #+#             */
/*   Updated: 2026/11/17 14:02:05 by midmhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_pushoperation.h"

// void	ft_swap_top(t_stack *s)
// {
// 	t_intnode	*node;

// 	if (!s || s->size <= 1)
// 		return ;
// 	node = s->head;
// 	s->head = s->head->next;
// 	if (s->size == 2)
// 		s->tail = node;
// 	if (s->head->next)
// 		s->head->next->prev = node;
// 	node->next = s->head->next;
// 	node->prev = s->head;
// 	s->head->next = node;
// 	s->head->prev = NULL;
// }

double	disorder(t_stack *s)
{
	t_intnode	*node;
	t_intnode	*nnode;
	int			total_pair;
	int			mistake;

	node = s->head;
	total_pair = 0;
	mistake = 0;
	while (node)
	{
		nnode = node->next;
		while (nnode)
		{
			total_pair++;
			if (node->num > nnode->num)
				mistake++;
			nnode = nnode->next;
		}
		node = node->next;
	}
	if (total_pair == 0)
		return (0.0);
	return (mistake / (double)total_pair);
}

void	ft_swap_top(t_stack *s)
{
	t_intnode	*n;
	t_intnode	*nn;

	if (!s || s->size <= 1)
		return ;
	n = ft_pop_front(s);
	nn = ft_pop_front(s);
	ft_push_front(s, n);
	ft_push_front(s, nn);
}

void	ft_push_top(t_stack *from, t_stack *to)
{
	if (!from || !to)
		return ;
	ft_push_front(to, ft_pop_front(from));
}

void	ft_rotate(t_stack *s)
{
	if (!s || s->size <= 1)
		return ;
	ft_push_back(s, ft_pop_front(s));
}

void	ft_reverse_rotate(t_stack *s)
{
	if (!s || s->size <= 1)
		return ;
	ft_push_front(s, ft_pop_back(s));
}
