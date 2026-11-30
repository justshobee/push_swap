/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_pushoperation_three.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: midmhand <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 23:27:06 by midmhand          #+#    #+#             */
/*   Updated: 2026/11/29 18:55:15 by midmhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_pushoperation.h"

void	ft_rrr(t_stack *a, t_stack *b, int silence)
{
	if (!a || !b)
		return ;
	if (a->size >= 2)
		ft_reverse_rotate(a);
	if (b->size >= 2)
		ft_reverse_rotate(b);
	if (!silence)
		ft_putstr_fd("rrr\n", 1);
}
