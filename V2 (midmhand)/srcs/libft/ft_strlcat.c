/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcat.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: midmhand <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/14 13:22:56 by midmhand          #+#    #+#             */
/*   Updated: 2026/10/14 14:15:14 by midmhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_strlcat(char *dst, const char *src, size_t size)
{
	size_t	i;
	size_t	j;
	size_t	srclen;
	size_t	dstlen;
	size_t	cpylen;

	i = 0;
	srclen = ft_strlen(src);
	if (size == 0)
		return (srclen);
	dstlen = ft_strlen(dst);
	j = dstlen;
	if (size <= dstlen)
		return (size + srclen);
	cpylen = size - dstlen - 1;
	while (src[i] && cpylen)
	{
		dst[j] = src[i];
		i++;
		j++;
		cpylen--;
	}
	dst[j] = '\0';
	return (dstlen + srclen);
}
