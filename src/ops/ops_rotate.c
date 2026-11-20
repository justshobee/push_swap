/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_rotate.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mochoubi <mochoubi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 08:20:49 by mochoubi          #+#    #+#             */
/*   Updated: 2026/11/20 08:20:58 by mochoubi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

//rotate
void    ra(t_stack *s, t_state *state)
{
    rotate(s);
    state->ra++;
    ft_printf("ra\n");
}

void    rb(t_stack *s, t_state *state)
{
    rotate(s);
    state->rb++;
    ft_printf("rb\n");
}

void    rr(t_stack *a, t_stack *b, t_state *state)
{
    rotate(a);
    rotate(b);
    state->rr++;
    ft_printf("ss\n");
}
