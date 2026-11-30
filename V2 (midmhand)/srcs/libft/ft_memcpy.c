/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcpy.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: midmhand <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/13 22:23:18 by midmhand          #+#    #+#             */
/*   Updated: 2026/10/14 11:08:12 by midmhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memcpy(void *dest, const void *src, size_t n)
{
	unsigned char		*pt;
	const unsigned char	*ptt;
	size_t				i;

	pt = (unsigned char *) dest;
	ptt = (const unsigned char *) src;
	i = 0;
	while (i < n)
	{
		pt[i] = ptt[i];
		i++;
	}
	return (dest);
}
