/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mochoubi <mochoubi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 10:27:37 by mochoubi          #+#    #+#             */
/*   Updated: 2026/11/30 11:39:35 by mochoubi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker_bonus.h"

void	strip_newline(char *line)
{
	int	len;

	len = ft_strlen(line);
	if (len > 0 && line[len - 1] == '\n')
		line[len - 1] = '\0';
}

void	fail(t_stack *a, t_stack *b, char *line)
{
	free(line);
	ft_stack_clear(b);
	exit_error(a, NULL);
}

void	read_ops(t_stack *a, t_stack *b)
{
	char	*line;

	line = get_next_line(0);
	while (line)
	{
		strip_newline(line);
		if (!exec_op(line, a, b))
			fail(a, b, line);
		free(line);
		line = get_next_line(0);
	}
}

int	main(int ac, char **av)
{
	t_stack	a;
	t_stack	b;

	if (ac < 2)
		return (0);
	ft_bzero(&a, sizeof(a));
	ft_bzero(&b, sizeof(b));
	parse_args_bonus(&a, av);
	if (has_duplicates(&a))
		exit_error(&a, NULL);
	read_ops(&a, &b);
	if (is_sorted(&a) && b.size == 0)
		ft_printf("OK\n");
	else
		ft_printf("KO\n");
	ft_stack_clear(&a);
	ft_stack_clear(&b);
	return (0);
}
