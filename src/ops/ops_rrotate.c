/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_rrotate.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mochoubi <mochoubi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 08:21:03 by mochoubi          #+#    #+#             */
/*   Updated: 2026/11/20 08:21:08 by mochoubi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

//reverse rotate
void    rra(t_stack *s, t_state *state)
{
    reverse_rotate(s);
    state->rra++;
    ft_printf("rra\n");
}

void    rrb(t_stack *s, t_state *state)
{
    reverse_rotate(s);
    state->rrb++;
    ft_printf("rrb\n");
}

void    rrr(t_stack *a, t_stack *b, t_state *state)
{
    reverse_rotate(a);
    reverse_rotate(b);
    state->rrr++;
    ft_printf("rrr\n");
}
