/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_stack_one.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: midmhand <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 17:25:20 by midmhand          #+#    #+#             */
/*   Updated: 2026/11/19 15:41:49 by midmhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_stack.h"

t_stack	*ft_create_stack(void)
{
	t_stack	*p;

	p = ft_calloc(1, sizeof(t_stack));
	if (!p)
		return (NULL);
	p->head = NULL;
	p->tail = NULL;
	return (p);
}

void	ft_push_front(t_stack *s, t_intnode *node)
{
	if (!s || !node)
		return ;
	node->prev = NULL;
	node->next = s->head;
	if (s->head)
		s->head->prev = node;
	else
		s->tail = node;
	s->head = node;
	s->size++;
}

void	ft_push_back(t_stack *s, t_intnode *node)
{
	if (!s || !node)
		return ;
	node->prev = s->tail;
	node->next = NULL;
	if (s->tail)
		s->tail->next = node;
	else
		s->head = node;
	s->tail = node;
	s->size++;
}

t_intnode	*ft_pop_front(t_stack *s)
{
	t_intnode	*node;

	if (!s || !s->head)
		return (NULL);
	node = s->head;
	s->head = s->head->next;
	if (s->head)
		s->head->prev = NULL;
	else
		s->tail = NULL;
	node->next = NULL;
	node->prev = NULL;
	s->size--;
	return (node);
}

t_intnode	*ft_pop_back(t_stack *s)
{
	t_intnode	*node;

	if (!s || !s->tail)
		return (NULL);
	node = s->tail;
	s->tail = s->tail->prev;
	if (s->tail)
		s->tail->next = NULL;
	else
		s->head = NULL;
	node->next = NULL;
	node->prev = NULL;
	s->size--;
	return (node);
}
