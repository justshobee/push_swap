/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memmove.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: midmhand <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/14 10:04:39 by midmhand          #+#    #+#             */
/*   Updated: 2026/10/14 11:09:36 by midmhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memmove(void *dest, const void *src, size_t n)
{
	unsigned char		*pt;
	const unsigned char	*ptt;
	size_t				i;

	pt = (unsigned char *) dest;
	ptt = (const unsigned char *) src;
	i = n - 1;
	if (dest == src || n == 0)
		return (dest);
	if (dest > src)
	{
		while (i > 0)
		{
			pt[i] = ptt[i];
			i--;
		}
		pt[0] = ptt[0];
	}
	else
		ft_memcpy(dest, src, n);
	return (dest);
}
