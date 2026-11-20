/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcmp.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mochoubi <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 10:44:04 by mochoubi          #+#    #+#             */
/*   Updated: 2026/10/17 11:47:31 by mochoubi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_memcmp(const void *s1, const void *s2, size_t n)
{
	unsigned char	*s;
	unsigned char	*ss;
	size_t			i;

	if (!s1 || !s2 || n == 0)
		return (0);
	i = 0;
	s = (unsigned char *)s1;
	ss = (unsigned char *)s2;
	while (i < n)
	{
		if (s[i] != ss[i])
			return ((unsigned char)s[i] - (unsigned char)ss[i]);
		i++;
	}
	return (0);
}
