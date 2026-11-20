/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mochoubi <mochoubi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 08:22:34 by mochoubi          #+#    #+#             */
/*   Updated: 2026/11/20 08:22:39 by mochoubi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int is_sorted(t_stack *a)
{
    t_node  *curr;
    t_node  *next;

    curr = a->head;
    while (curr)
    {
        next = curr->next;
        while (next)
        {
            if (curr->data > next->data)
                return (0);
            next = next->next;
        }
        curr = curr->next;
    }
    return (1);
}

void    assign_indeces(t_stack *a)
{
    int count;
    t_node  *curr;
    t_node  *tmp;

    count = 0;
    curr = a->head;
    while (curr)
    {
        tmp = a->head;
        count = 0;
        while (tmp)
        {
            if (curr->data > tmp->data)
                count++;
            tmp = tmp->next;
        }
        curr->index = count;
        curr = curr->next;
    }
}
