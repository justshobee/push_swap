/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mochoubi <mochoubi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/06 10:05:07 by mochoubi          #+#    #+#             */
/*   Updated: 2026/11/26 10:20:52 by mochoubi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*ft_sjoin(char **s1, char *s2)
{
	char	*s;
	size_t	s1len;
	size_t	s2len;
	size_t	size;

	if (!*s1 || !s2)
		return (NULL);
	s = NULL;
	s1len = ft_strlen(*s1);
	s2len = ft_strlen(s2);
	size = s1len + s2len;
	s = malloc(sizeof(char) * (size + 1));
	if (!s)
		return (NULL);
	ft_memcpy(s, *s1, s1len);
	ft_memcpy(s + s1len, s2, s2len + 1);
	return (free(*s1), *s1 = NULL, s);
}
