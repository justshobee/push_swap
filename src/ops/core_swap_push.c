/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   core_swap_push.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mochoubi <mochoubi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 08:20:26 by mochoubi          #+#    #+#             */
/*   Updated: 2026/11/20 08:20:34 by mochoubi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void    swap(t_stack *s)
{
    t_node  *a;
    t_node  *b;
    t_node  *next;

    if (s->size < 2)
        return ;
    a = s->head;
    b = a->next;
    a->prev = a->next;
    b->prev = NULL;
    next = b->next;
    if (next != NULL)
        next->prev = a;
    a->next = next;
    b->next = a;
    s->head = b;
    if (s->size == 2)
        s->tail = s->head->next;
}

void    push(t_stack *src, t_stack *dst)
{
    t_node  *tmp;

    if (!src->head)
        return ;
    tmp = src->head;
    if (tmp->next != NULL)
        tmp->next->prev = NULL;
    if (tmp->next == NULL)
        src->tail = NULL;
    src->head = tmp->next;
    src->size--;
    tmp->next = NULL;
    ft_stack_add_front(dst, tmp);
}
