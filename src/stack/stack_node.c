/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_node.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mochoubi <mochoubi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 08:22:22 by mochoubi          #+#    #+#             */
/*   Updated: 2026/11/20 08:22:30 by mochoubi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_node	*ft_node_new(int data)
{
	t_node	*tmp;

	tmp = NULL;
	tmp = malloc(sizeof(t_node));
	if (!tmp)
		return (NULL);
	tmp->data = data;
	tmp->next = NULL;
	tmp->prev = NULL;
    tmp->index = 0;
	return (tmp);
}

void	ft_stack_add_back(t_stack *s, t_node *newlst)
{

    if (!s->head)
    {
        s->head = newlst;
        s->tail = newlst;
        s->size++;
        return ;
    }
    newlst->prev = s->tail;
    s->tail->next = newlst;
    s->tail = newlst;
    s->size++;
}

void	ft_stack_add_front(t_stack *s, t_node *newlst)
{
    if (!s->head)
    {
        s->head = newlst;
        s->tail = newlst;
        s->size++;
        return ;
    }
    s->head->prev = newlst;
    newlst->next = s->head;
    s->head = newlst;
    s->size++;
}


int ft_check_node_new(t_stack *s, int val)
{
    t_node  *tmp;

    tmp = ft_node_new(val);
    if (!tmp)
        return (0);
    ft_stack_add_back(s, tmp);
    return (1);
}
