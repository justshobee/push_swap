/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_intnode.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: midmhand <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 17:43:35 by midmhand          #+#    #+#             */
/*   Updated: 2026/11/26 18:17:40 by midmhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_intnode.h"

t_intnode	*create_intnode(int val)
{
	t_intnode	*p;

	p = ft_calloc(1, sizeof(t_intnode));
	if (!p)
		return (NULL);
	p->next = NULL;
	p->prev = NULL;
	p->num = val;
	return (p);
}

int	ft_is_in_list(t_intnode *p, int val)
{
	t_intnode	*n;

	n = p;
	while (n)
	{
		if (n->num == val)
			return (1);
		n = n->next;
	}
	return (0);
}

int	ft_free_intnode(t_intnode *p)
{
	if (!p)
		return (0);
	free(p);
	return (1);
}
