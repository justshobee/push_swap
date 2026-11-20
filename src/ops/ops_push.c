/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_push.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mochoubi <mochoubi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 08:20:40 by mochoubi          #+#    #+#             */
/*   Updated: 2026/11/20 19:48:28 by mochoubi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

//push
void    pa(t_stack *a, t_stack *b, t_state *state)
{
    push(a, b);
    state->pa++;
    ft_printf("pa\n");
}

void    pb(t_stack *a, t_stack *b, t_state *state)
{
    push(b, a);
    state->pb++;
    ft_printf("pb\n");
}
