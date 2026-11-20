/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mochoubi <mochoubi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 08:24:34 by mochoubi          #+#    #+#             */
/*   Updated: 2026/11/20 16:02:01 by mochoubi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	finish_parsing(t_stack *a, t_stack *b, int *strategy, int *bench)
{
    double  disorder;
    int     adp_choice;
    t_state state;

    if (has_duplicates(a))
        exit_error(a, NULL);
    assign_indeces(a);
    disorder = (double)compute_disorder(a);
    ft_bzero(&state, sizeof(t_state));
    if (*strategy == ADAPTIVE)
    {
        adaptive_choice(disorder, &adp_choice);
        sort_stack(a, b, adp_choice, &state);
    }else
        sort_stack(a, b, *strategy, &state);
    ft_printf("\n\n");
    if (*bench)
        print_bench(disorder, *strategy, &state, adp_choice);
}

int     main(int size, char **args)
{
    t_stack     a;
    t_stack     b;
    int     strategy;
    int     bench;


    if (size < 2)
        return (0);
    a.head = NULL; a.tail = NULL; a.size = 0;
    b.head = NULL; b.tail = NULL; b.size = 0;
    //
    //
    //
    //
    strategy = ADAPTIVE;
    bench = 0;
    parse_args(&a, size, args, &strategy, &bench);
    if (a.size == 0)
        return (0);
    finish_parsing(&a, &b, &strategy, &bench);
    // ft_printf("\n");
    // print_test(&a, strategy, bench);
    ft_stack_clear(&a);
    return (0);
}
