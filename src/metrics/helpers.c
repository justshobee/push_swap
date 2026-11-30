/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helpers.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mochoubi <mochoubi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 11:30:48 by mochoubi          #+#    #+#             */
/*   Updated: 2026/11/30 13:10:11 by mochoubi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	put_stat(char *label, int value)
{
	ft_putstr_fd(label, 2);
	ft_putnbr_fd(value, 2);
}

void	print_disorder(double disorder)
{
	int	x;

	if (disorder == 0.00)
	{
			ft_putstr_fd("[bench] disorder: 0.00%\n", 2);
			return ;
	}
	x = (int)(disorder * 10000 + 0.5);
	ft_putstr_fd("[bench] disorder: ", 2);
	ft_putnbr_fd(x / 100, 2);
	ft_putstr_fd(".", 2);
	ft_putnbr_fd((x % 100) / 10, 2);
	ft_putnbr_fd(x % 10, 2);
	ft_putstr_fd("%\n", 2);
}

void	put_class(int kind)
{
	if (kind == SIMPLE)
		ft_putstr_fd("O(n^2)\n", 2);
	else if (kind == MEDIUM)
		ft_putstr_fd("O(n√n)\n", 2);
	else
		ft_putstr_fd("O(nlogn)\n", 2);
}

void	put_strategy(int strategy, int adp_choice)
{
	int	kind;

	kind = strategy;
	ft_putstr_fd("[bench] strategy: ", 2);
	if (strategy == ADAPTIVE)
	{
		ft_putstr_fd("Adaptive / ", 2);
		kind = adp_choice;
	}
	else if (strategy == SIMPLE)
		ft_putstr_fd("Simple / ", 2);
	else if (strategy == MEDIUM)
		ft_putstr_fd("Medium / ", 2);
	else
		ft_putstr_fd("Complex / ", 2);
	put_class(kind);
}
