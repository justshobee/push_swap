/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstmap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mochoubi <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/19 15:05:55 by mochoubi          #+#    #+#             */
/*   Updated: 2026/10/20 08:45:19 by mochoubi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

t_list	*ft_lstmap(t_list *lst, void *(*f)(void *), void (*del)(void *))
{
	t_list	*head;
	t_list	*ptr;
	t_list	*new_node;
	void	*d;

	if (!lst || !f || !del)
		return (NULL);
	head = NULL;
	ptr = lst;
	d = NULL;
	while (ptr)
	{
		d = f(ptr->content);
		new_node = ft_lstnew(d);
		if (!new_node)
		{
			del(d);
			ft_lstclear(&head, del);
			return (NULL);
		}
		ft_lstadd_back(&head, new_node);
		ptr = ptr->next;
	}
	return (head);
}
