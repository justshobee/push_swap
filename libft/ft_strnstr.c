/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strnstr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mochoubi <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 12:00:02 by mochoubi          #+#    #+#             */
/*   Updated: 2026/10/26 12:11:15 by mochoubi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	is_match(char *s, const char *find, size_t len)
{
	size_t	i;

	i = 0;
	while (i < len && find[i])
	{
		if (s[i] != find[i])
			return (0);
		i++;
	}
	if (find[i] == '\0')
		return (1);
	return (0);
}

char	*ft_strnstr(const char *big, const char *little, size_t len)
{
	size_t	i;

	if (!big || !little)
		return (NULL);
	i = 0;
	if (little[i] == '\0')
		return ((char *)big);
	while (i < len && big[i])
	{
		if (big[i] == little[0])
		{
			if (is_match((char *)(big + i), little, len - i))
				return ((char *)(big + i));
		}
		i++;
	}
	return (NULL);
}
