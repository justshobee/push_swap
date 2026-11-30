/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstclear.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: midmhand <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/22 00:02:37 by midmhand          #+#    #+#             */
/*   Updated: 2026/10/29 19:11:11 by midmhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstclear(t_list **lst, void (*del)(void*))
{
	t_list	*ct;
	t_list	*nt;

	ct = *lst;
	if (!ct || !del)
		return ;
	nt = ct->next;
	while (nt)
	{
		del(ct->content);
		free(ct);
		ct = nt;
		nt = nt->next;
	}
	del(ct->content);
	free(ct);
	*lst = NULL;
}
