/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtrim.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mochoubi <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/18 15:29:51 by mochoubi          #+#    #+#             */
/*   Updated: 2026/10/22 09:50:10 by mochoubi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	ft_is_there(const char *set, char c)
{
	int	i;

	i = 0;
	while (set[i])
	{
		if (set[i] == c)
			return (1);
		i++;
	}
	return (0);
}

char	*ft_strtrim(char const *s, char const *set)
{
	int		start;
	int		end;
	int		i;
	char	*str;

	if (!s || !set)
		return (NULL);
	i = 0;
	while (s[i] && ft_is_there(set, s[i]))
		i++;
	start = i;
	i = ft_strlen(s) - 1;
	while (i >= 0 && ft_is_there(set, s[i]))
		i--;
	end = i + 1;
	i = end - start;
	if (i < 0)
		i = 0;
	str = malloc(sizeof(char) * (i + 1));
	if (!str)
		return (NULL);
	ft_memcpy(str, s + start, i);
	str[i] = '\0';
	return (str);
}
