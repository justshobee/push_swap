/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_stack_two.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: midmhand <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 20:43:16 by midmhand          #+#    #+#             */
/*   Updated: 2026/11/19 15:42:08 by midmhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_stack.h"

void	ft_free_stack(t_stack *s)
{
	if (!s)
		return ;
	while (s->head)
		ft_free_intnode(ft_pop_front(s));
	free(s);
}
