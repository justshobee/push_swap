/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_parsing.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: midmhand <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 18:56:46 by midmhand          #+#    #+#             */
/*   Updated: 2026/11/26 18:16:39 by midmhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PARSING_H
# define FT_PARSING_H

# include "ft_push_sort.h"
# include <limits.h>

/* strategies */
# define ADAPTIVE	0
# define SIMPLE		1
# define MEDIUM		2
# define COMPLEX	3
# define BENCH		42

/* ---------- parsing ---------- */
void	ft_parse_args(t_stack *a, char **args, int *strategy,
			int *bench);
void	take_token_helper(t_stack *s, char **list, int i);
void	take_token(t_stack *s, char **list, int *strategy, int *bench);
int		is_start_minus(char *s);
int		check_flag(char *s, int *strategy, int *bench);
int		is_valid_int(char *s);
int		check_overflow(long res, int digit, int sign);
int		ft_atoi_safe(char *s, int *out);
int		has_duplicates(t_stack *s);
void	exit_error(t_stack *a, char **list);
void	free_list(char **list);

#endif
