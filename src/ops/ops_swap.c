/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_swap.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mochoubi <mochoubi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 08:21:13 by mochoubi          #+#    #+#             */
/*   Updated: 2026/11/20 08:21:17 by mochoubi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
// swap
void    sa(t_stack *s, t_state *state)
{
    swap(s);
    state->sa++;
    ft_printf("sa\n");
}

void    sb(t_stack *s, t_state *state)
{
    swap(s);
    state->sb++;
    ft_printf("sb\n");
}

void    ss(t_stack *a, t_stack *b, t_state *state)
{
    swap(a);
    swap(b);
    state->ss++;
    ft_printf("ss\n");
}
