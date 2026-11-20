/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_clear.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mochoubi <mochoubi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 08:22:10 by mochoubi          #+#    #+#             */
/*   Updated: 2026/11/20 08:22:17 by mochoubi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	ft_stack_delone(t_stack *s)
{
    t_node  *next;

    if (!s->head)
        return ;
    next = s->head->next;
    free(s->head);
    if (next)
        next->prev = NULL;
    else
        s->tail = NULL;
    s->head = next;
    s->size--;
}

void	ft_stack_clear(t_stack *s)
{
    while (s->head)
        ft_stack_delone(s);
}
