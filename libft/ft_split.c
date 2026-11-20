/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mochoubi <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/18 16:39:06 by mochoubi          #+#    #+#             */
/*   Updated: 2026/10/26 11:42:01 by mochoubi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	ft_count_word(const char *s, char c)
{
	int		i;
	int		count;

	i = 0;
	count = 0;
	while (s[i])
	{
		if (s[i] != c)
		{
			if (i == 0 || s[i - 1] == c)
				count++;
		}
		i++;
	}
	return (count);
}

static int	ft_len(const char *s, char c)
{
	int		i;
	int		len;

	i = 0;
	len = 0;
	while (s[i] == c && s[i])
		i++;
	while (s[i] != c && s[i])
	{
		i++;
		len++;
	}
	return (len);
}

static char	*ft_strcpy(char *dest, char *src, char c, int *index)
{
	int		i;
	int		j;

	i = 0;
	j = 0;
	while (src[i] == c && src[i])
		i++;
	while (src[i] != c && src[i])
	{
		dest[j] = src[i];
		i++;
		j++;
	}
	dest[j] = '\0';
	*index += i;
	return (dest);
}

char	**ft_split(char const *s, char c)
{
	char	**list;
	int		size;
	int		index;
	int		i;

	if (!s)
		return (NULL);
	size = ft_count_word(s, c);
	list = (char **)malloc(sizeof(char *) * (size + 1));
	if (!list)
		return (NULL);
	i = 0;
	index = 0;
	while (i < size)
	{
		list[i] = malloc(sizeof(char) * (ft_len((char *)(s + index), c) + 1));
		if (!list[i])
		{
			while (i-- > 0)
				free(list[i]);
			return (free(list), NULL);
		}
		ft_strcpy(list[i++], (char *)(s + index), c, &index);
	}
	return (list[i] = NULL, list);
}
