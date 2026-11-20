/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   core_rotate.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mochoubi <mochoubi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 08:20:15 by mochoubi          #+#    #+#             */
/*   Updated: 2026/11/20 08:20:21 by mochoubi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void    rotate(t_stack *s)
{
    t_node  *tmp;

    if (s->size < 2)
        return ;
    tmp = s->head;
    if (tmp->next != NULL)
        tmp->next->prev = NULL;
    s->head = tmp->next;
    tmp->next = NULL;
    tmp->prev = s->tail;
    s->tail->next = tmp;
    s->tail = tmp;
}

void    reverse_rotate(t_stack *s)
{
    t_node  *tmp;

    if (s->size < 2)
        return ;
    tmp = s->tail;
    s->tail = s->tail->prev;
    s->tail->next = NULL;
    tmp->prev = NULL;
    s->size--;
    ft_stack_add_front(s, tmp);
}
