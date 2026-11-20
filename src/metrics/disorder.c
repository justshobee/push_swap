/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   disorder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mochoubi <mochoubi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 08:20:03 by mochoubi          #+#    #+#             */
/*   Updated: 2026/11/20 08:20:09 by mochoubi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

double  compute_disorder(t_stack *a)
{
    t_node  *curr;
    t_node  *next;
    double disorder;
    int mistakes;

    curr = a->head;
    mistakes = 0;
    while (curr)
    {
        next = curr->next;
        while (next)
        {
            if (curr->data > next->data)
                mistakes++;
            next = next->next;
        }
        curr = curr->next;
    }
    disorder = (double)mistakes / ((a->size * (a->size - 1)) / 2);
    return (disorder);
}

void    adaptive_choice(double disorder, int *adp_choice)
{
    if (disorder < 0.2)
        *adp_choice = SIMPLE;
    else if (disorder >= 0.2 && disorder < 0.5)
        *adp_choice = MEDIUM;
    else if (disorder >= 0.5)
        *adp_choice = COMPLEX;
}
