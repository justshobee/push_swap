/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mochoubi <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/18 15:12:47 by mochoubi          #+#    #+#             */
/*   Updated: 2026/10/18 15:21:22 by mochoubi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strjoin(char const *s1, char const *s2)
{
	char	*s;
	size_t	s1len;
	size_t	s2len;
	size_t	size;

	if (!s1 || !s2)
		return (NULL);
	s = NULL;
	s1len = ft_strlen(s1);
	s2len = ft_strlen(s2);
	size = s1len + s2len;
	s = malloc(sizeof(char) * (size + 1));
	if (!s)
		return (NULL);
	ft_memcpy(s, s1, s1len);
	ft_memcpy(s + s1len, s2, s2len + 1);
	return (s);
}
