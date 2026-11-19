/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: midmhand <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 23:12:02 by midmhand          #+#    #+#             */
/*   Updated: 2026/10/18 18:59:27 by midmhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static size_t	ft_countword(const char *s, char sep)
{
	size_t	i;
	size_t	n;
	size_t	state;

	i = 0;
	n = 0;
	state = 0;
	while (s[i])
	{
		if (s[i] != sep && !state)
		{
			n++;
			state = 1;
		}
		else if (s[i] == sep)
			state = 0;
		i++;
	}
	return (n);
}

static void	ft_farray(char **p, size_t end)
{
	size_t	i;

	i = 0;
	while (i < end)
	{
		free(p[i]);
		i++;
	}
	free(p);
}

static int	ft_isalcvalid(char **p, size_t i, size_t st, size_t ed)
{
	p[i] = malloc(sizeof(char) * (ed - st) + 1);
	if (!p)
	{
		ft_farray(p, ed);
		return (0);
	}
	return (1);
}

static int	ft_fillarray(char **p, const char *s, char sep, size_t nword)
{
	size_t	i;
	size_t	st;
	size_t	ed;

	i = 0;
	st = 0;
	ed = 0;
	while (i < nword)
	{
		while (s[ed] == sep)
			ed++;
		st = ed;
		while (s[ed] && s[ed] != sep)
			ed++;
		if (!ft_isalcvalid(p, i, st, ed))
			return (0);
		ft_strlcpy(&p[i][0], s + st, (ed - st) + 1);
		ed++;
		i++;
	}
	p[i] = NULL;
	return (1);
}

char	**ft_split(char const *s, char c)
{
	char	**p;
	size_t	n;
	size_t	len;

	n = ft_countword(s, c);
	len = ft_strlen(s);
	p = malloc(sizeof(char *) * (n + 1));
	if (!p)
		return (NULL);
	if (len == 0)
	{
		p[0] = NULL;
		return (p);
	}
	if (!ft_fillarray(p, s, c, n))
		return (NULL);
	return (p);
}
