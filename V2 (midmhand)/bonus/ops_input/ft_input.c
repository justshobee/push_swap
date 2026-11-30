/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_input.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: midmhand <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 13:45:30 by midmhand          #+#    #+#             */
/*   Updated: 2026/11/30 10:10:39 by midmhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_checker.h"

static int	ft_input_init(size_t *i, size_t *buff_size, char *c, char **buff)
{
	*i = 0;
	*buff_size = 2;
	*c = 1;
	*buff = ft_calloc(*buff_size, sizeof(char));
	if (!*buff)
		return (0);
	return (1);
}

static void	ft_init_ops(char ops[11][4])
{
	ft_strlcpy(ops[0], "sa", 4);
	ft_strlcpy(ops[1], "sb", 4);
	ft_strlcpy(ops[2], "ss", 4);
	ft_strlcpy(ops[3], "pa", 4);
	ft_strlcpy(ops[4], "pb", 4);
	ft_strlcpy(ops[5], "ra", 4);
	ft_strlcpy(ops[6], "rb", 4);
	ft_strlcpy(ops[7], "rr", 4);
	ft_strlcpy(ops[8], "rra", 4);
	ft_strlcpy(ops[9], "rrb", 4);
	ft_strlcpy(ops[10], "rrr", 4);
}

static int	ft_op_validator(char *s)
{
	char	ops[11][4];
	int		i;

	if (!s)
		return (0);
	ft_init_ops(ops);
	i = 0;
	while (i < 11)
	{
		if (ft_strncmp(s, ops[i], ft_strlen(ops[i]) + 1) == 0)
			return (1);
		i++;
	}
	return (0);
}

static int	ft_input_helper(unsigned char c, char *buff,
		size_t idx, size_t *tracker)
{
	if (c == '\n')
	{
		if (!ft_op_validator(buff + *tracker))
			return (0);
		buff[idx] = ' ';
		*tracker = idx + 1;
	}
	else
		buff[idx] = c;
	return (1);
}

char	*ft_input(void)
{
	char	c;
	char	*buff;
	size_t	buff_size;
	size_t	i;
	size_t	j;

	j = 0;
	if (!ft_input_init(&i, &buff_size, &c, &buff))
		return (NULL);
	while (c)
	{
		c = ft_getchar();
		if ((i + 1) == buff_size)
		{
			if (ft_realloc((void **)&buff, buff_size, buff_size + 2))
				buff_size += 2;
			else
				return (NULL);
		}
		if (!ft_input_helper(c, buff, i, &j))
			return (free(buff), NULL);
		i++;
	}
	return (buff);
}
