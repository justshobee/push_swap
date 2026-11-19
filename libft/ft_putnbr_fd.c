/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr_fd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: midmhand <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/18 23:45:04 by midmhand          #+#    #+#             */
/*   Updated: 2026/10/18 23:56:39 by midmhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_putnbr_fd(int n, int fd)
{
	size_t	size;
	char	*s;

	s = ft_itoa(n);
	if (!s)
		return ;
	size = ft_strlen(s);
	write(fd, s, size);
	free(s);
}
