/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_checker.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: midmhand <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 19:33:03 by midmhand          #+#    #+#             */
/*   Updated: 2026/11/27 18:41:08 by midmhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_CHECKER_H
# define FT_CHECKER_H

# include "ft_push_swap.h"

void	ft_input_handler(t_stack *a, t_stack *b, char **s, char ***arr);
void	ft_sort_simulation(t_stack *a, t_stack *b, char **arr);
char	*ft_input(void);

#endif
