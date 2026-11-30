/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtrim.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: midmhand <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 13:52:58 by midmhand          #+#    #+#             */
/*   Updated: 2026/10/17 23:11:49 by midmhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	ft_isinstr(const char *s, char c)
{
	size_t	i;
	int		r;

	i = 0;
	r = 0;
	while (s[i])
	{
		if (s[i] == c)
			r = 1;
		i++;
	}
	return (r);
}

static char	*ft_emptystr(void)
{
	char	*p;

	p = malloc(sizeof(char) * 1);
	if (!p)
		return (NULL);
	p[0] = '\0';
	return (p);
}

static void	ft_strbcpy(char *dest, const char *src, size_t istart, size_t iend)
{
	size_t	i;

	i = 0;
	while (istart < iend)
	{
		dest[i] = src[istart];
		i++;
		istart++;
	}
	dest[i] = '\0';
}

char	*ft_strtrim(char const *s1, char const *set)
{
	size_t	l;
	size_t	r;
	char	*p;

	l = 0;
	r = ft_strlen(s1);
	if (r == 0)
		return (ft_emptystr());
	while (s1[l] && ft_isinstr(set, s1[l]))
		l++;
	while (r > l && ft_isinstr(set, s1[r - 1]))
		r--;
	if (l > r)
		return (ft_emptystr());
	p = malloc(sizeof(char) * (r - l) + 1);
	if (!p)
		return (NULL);
	ft_strbcpy(p, s1, l, r);
	return (p);
}
