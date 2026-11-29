/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: midmhand <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/14 21:30:39 by midmhand          #+#    #+#             */
/*   Updated: 2026/10/19 14:54:04 by midmhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memchr(const void *s, int c, size_t n)
{
	unsigned char	*p;
	void			*ps;
	size_t			i;

	p = (unsigned char *)s;
	ps = (void *)s;
	i = 0;
	while (i < n)
	{
		if (p[i] == (unsigned char) c)
			return (ps + i);
		i++;
	}
	return (NULL);
}
