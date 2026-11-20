/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_stack.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mochoubi <mochoubi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 08:19:15 by mochoubi          #+#    #+#             */
/*   Updated: 2026/11/20 08:19:30 by mochoubi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void    sort_stack(t_stack *a, t_stack *b, int strategy, t_state *state)
{
    if (is_sorted(a))
        return ;
    else if (strategy == SIMPLE)
        simple_sort(a, b, state);
    else if (strategy == MEDIUM)
        medium_sort(a, b, state);
    else if (strategy == COMPLEX)
        complex_sort(a, b, state);
}
