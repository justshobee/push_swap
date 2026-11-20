/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcat.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mochoubi <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/15 16:50:39 by mochoubi          #+#    #+#             */
/*   Updated: 2026/10/21 10:50:26 by mochoubi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static size_t	check_null(char *dest, size_t size)
{
	size_t	i;

	i = 0;
	while (i < size)
	{
		if (dest[i] == '\0')
			return (i);
		i++;
	}
	return (i);
}

size_t	ft_strlcat(char *dst, const char *src, size_t size)
{
	size_t	i;
	size_t	dlen;
	size_t	slen;
	size_t	tofill;

	if (!dst || !src)
		return (0);
	slen = ft_strlen(src);
	i = check_null(dst, size);
	if (i == size)
		return (size + slen);
	dlen = i;
	i = 0;
	tofill = size - dlen - 1;
	while (src[i] && tofill--)
	{
		dst[dlen + i] = src[i];
		i++;
	}
	dst[dlen + i] = '\0';
	return (dlen + slen);
}
