/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mochoubi <mochoubi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 08:24:34 by mochoubi          #+#    #+#             */
/*   Updated: 2026/11/20 08:24:50 by mochoubi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int     main(int size, char **args)
{
    t_stack     a;
    t_stack     b;
    int     strategy;
    int     bench;
    double  disorder;
    int     adp_choice;
    t_state state;

    if (size < 2)
        return (0);
    a.head = NULL; a.tail = NULL; a.size = 0;
    b.head = NULL; b.tail = NULL; b.size = 0;

    strategy = ADAPTIVE;
    bench = 0;
    ft_bzero(&state, sizeof(t_state));
    parse_args(&a, size, args, &strategy, &bench);
    if (a.size == 0)
        return (0);
    if (has_duplicates(&a))
        exit_error(&a, NULL);
    //here stack is ready to working on it and sort it
    assign_indeces(&a);
    disorder = (double)compute_disorder(&a);
    if (strategy == ADAPTIVE)
    {
        adaptive_choice(disorder, &adp_choice);
        sort_stack(&a, &b, adp_choice, &state);
    }else
        sort_stack(&a, &b, strategy, &state);
    //parsing ok now lets move to next pipeline
    ft_printf("\n");
    if (bench)
        print_bench(disorder, strategy, state, adp_choice);
    ft_printf("\n");
    print_test(&a, strategy, bench);
    ft_stack_clear(&a);

    return (0);
}
