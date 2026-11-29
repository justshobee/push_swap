/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_getchar.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: midmhand <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 10:35:33 by midmhand          #+#    #+#             */
/*   Updated: 2026/11/24 10:44:30 by midmhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_getchar(void)
{
	unsigned char	c;
	int				status;

	status = read(0, &c, 1);
	if (status == 0 || status == -1)
		return (0);
	return ((int)c);
}
