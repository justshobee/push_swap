#include "push_swap.h"

void	ft_stack_delone(t_stack *s)
{
    t_node  *next;

    if (!s->head)
        return ;
    next = s->head->next;
    free(s->head);
    if (next)
        next->prev = NULL;
    s->head = next;
    s->size--;
}

void	ft_stack_clear(t_stack *s)
{
    while (s->head)
        ft_stack_delone(s);
    s->tail = NULL;
}

void    free_list(char **list)
{
    int     i;

    if (!list)
        return ;    
    i = 0;
    while (list[i])
    {
        free(list[i]);
        i++;
    }
    free(list);
}

void    exit_error(t_stack *a, char **list)
{
    free_list(list);
    if (a->head != NULL)
        ft_stack_clear(a);
    write(2, "Error\n", 6);
    exit(1);
}

t_node	*ft_node_new(int data)
{
	t_node	*tmp;

	tmp = NULL;
	tmp = malloc(sizeof(t_node));
	if (!tmp)
		return (NULL);
	tmp->data = data;
	tmp->next = NULL;
	tmp->prev = NULL;
    tmp->index = 0;
	return (tmp);
}

void	ft_stack_add_back(t_stack *s, t_node *newlst)
{

    if (!s->head)
    {
        s->head = newlst;
        s->tail = newlst;
        s->size++;
        return ;
    }
    newlst->prev = s->tail;
    s->tail->next = newlst;
    s->tail = newlst;
    s->size++;
}

int ft_check_node_new(t_stack *s, int val)
{
    t_node  *tmp;

    tmp = ft_node_new(val);
    if (!tmp)
        return (0);
    ft_stack_add_back(s, tmp);
    return (1);
}

int is_start_minus(char *s)
{

    if (s[0] == '-' && s[1] == '-')
        return (1);
    return (0);
}

int check_flag(char *s, int *strategy, int *bench)
{
    if (ft_strncmp(s, "adaptive", ft_strlen("adaptive") + 1) == 0)
        *strategy = ADAPTIVE;
    else if (ft_strncmp(s, "simple", ft_strlen("simple") + 1) == 0)
        *strategy = SIMPLE;
    else if (ft_strncmp(s, "medium", ft_strlen("medium") + 1) == 0)
        *strategy = MEDIUM;
    else if (ft_strncmp(s, "complex", ft_strlen("complex") + 1) == 0)
        *strategy = COMPLEX;
    else if (ft_strncmp(s, "bench", ft_strlen("bench") + 1) == 0)   
        *bench = BENCH;
    else
        return (0);
    return (1);
}

int is_valid_int(char *s)
{
    int i;

    i = 0;
    if (!s || s[i] == '\0')
        return (0);
    if (s[i] == '-' || s[i] == '+')
        i++;
    if (s[i] == '\0')
        return (0);
    while (s[i])
    {
        if (!ft_isdigit(s[i]))
            return (0);
        i++;
    }
    return (1);
}

int check_overflow(long res, int digit, int sign)
{
    if (sign == 1)
    {
        if (res > (INT_MAX - digit) / 10)
            return (1);
    }
    else
    {
        if (-res < (INT_MIN + digit) / 10)
            return (1);
    }
    return (0);
}

int ft_atoi_safe(char *s, int *out)
{
    long    res;
    int     sign;
    int     i;

    i = 0;
    res = 0;
    sign = 1;
    if (s[i] == '-' || s[i] == '+')
    {
        if (s[i] == '-')
            sign = -sign;
        i++;
    }
    while (ft_isdigit(s[i]))
    {
        if (check_overflow(res, s[i] - '0', sign))
            return (1);
        res = res * 10 + (s[i++] - '0');
    }
    *out = res * sign;
    return (0);
}

void    take_token(t_stack *s, char **list, int *strategy, int *bench)
{
    int i;
    int val;

    i = 0;
    while (list[i])
    {
        if (is_start_minus(list[i]))
        {
            if (!check_flag(list[i] + 2, strategy, bench))
                exit_error(s, list);
        } else if (is_valid_int(list[i]))
        {
            if (ft_atoi_safe(list[i], &val) == 1 || !ft_check_node_new(s, val))
                exit_error(s, list);
        } else
            exit_error(s, list);
        i++;
    }
    free_list(list);
}

int has_duplicates(t_stack *s)
{
    t_node  *curr;
    t_node  *next;

    curr = s->head;
    while (curr)
    {
        next = curr->next;
        while (next)
        {
            if (curr->data == next->data)
                return (1);
            next = next->next;
        }
        curr = curr->next;
    }
    return (0);
}

void    parse_args(t_stack *a, int size, char **args, int *strategy, int *bench)
{
    int     i;
    char    **list;

    i = 1;
    while (i < size)
    {
        list = ft_split(args[i], ' ');
        if (!list || !list[0])
            exit_error(a, list);
        take_token(a, list, strategy, bench);
        i++;
    }    
}

int is_sorted(t_stack *a)
{
    t_node  *curr;
    t_node  *next;

    curr = a->head;
    while (curr)
    {
        next = curr->next;
        while (next)
        {
            if (curr->data > next->data)
                return (0);
            next = next->next;
        }
        curr = curr->next;
    }
    return (1);
}

void    assign_indeces(t_stack *a)
{
    int count;
    t_node  *curr;
    t_node  *tmp;

    count = 0;
    curr = a->head;
    while (curr)
    {
        tmp = a->head;
        count = 0;
        while (tmp)
        {
            if (curr->data > tmp->data)
                count++;
            tmp = tmp->next;
        }
        curr->index = count;
        curr = curr->next;
    }
}

double  compute_disorder(t_stack *a)
{
    t_node  *curr;
    t_node  *next;
    double disorder;
    int mistakes;

    curr = a->head;
    mistakes = 0;
    while (curr)
    {
        next = curr->next;
        while (next)
        {
            if (curr->data > next->data)
                mistakes++;
            next = next->next;
        }
        curr = curr->next;
    }
    disorder = (double)mistakes / ((a->size * (a->size - 1)) / 2);
    return (disorder);
}

void    adaptive_choice(double disorder, int *adp_choice)
{
    if (disorder < 0.2)
        *adp_choice = SIMPLE;
    else if (disorder >= 0.2 && disorder < 0.5)
        *adp_choice = MEDIUM;
    else if (disorder >= 0.5)
        *adp_choice = COMPLEX;
}

// from here you can put the function of sorting

void    simple_sort(t_stack *a, t_stack *b, t_state *state)
{
    ft_printf("Bubble sort\n");
}
void    medium_sort(t_stack *a, t_stack *b, t_state *state)
{
    ft_printf("Chunk or backet sort\n");
}
void    complex_sort(t_stack *a, t_stack *b, t_state *state)
{
    ft_printf("Merge sort\n");
}

void    print_bench(double disorder, int strategy, t_state *st, int adp_choice)
{
    ft_printf("[bench] disorder: %d%%\n", (int)(disorder * 100));
    if (strategy == SIMPLE)
        ft_printf("[bench] strategy: Simple / O(n^2)\n");
    else if (strategy == MEDIUM)
        ft_printf("[bench] strategy: Medium / O(n√n)\n");
    else if (strategy == COMPLEX)
        ft_printf("[bench] strategy: Complex / O(nlogn)\n");
    else if (strategy == ADAPTIVE)
    {
        if (adp_choice == SIMPLE)
            ft_printf("[bench] strategy: Adaptive / O(n^2)\n");
        else if (adp_choice == MEDIUM)
            ft_printf("[bench] strategy: Adaptive / O(n√n)\n");
        else if (adp_choice == COMPLEX)
            ft_printf("[bench] strategy: Adaptive / O(nlogn)\n");
    }
    ft_printf("[bench] total_ops: %d\n", st->total);
    ft_printf("[bench] sa: %d sb: %d ss: %d pa: %d pb: %d\n", st->sa, st->sb, st->ss);
    ft_printf("[bench] ra: %d rb: %d rr: %d ", st->ra, st->rb, st->rr);
    ft_printf("rra: %d rrb: %d rrr: %d\n", st->rra, st->rrb, st->rrr);
}

void    sort_stack(t_stack *a, t_stack *b, int strategy, t_state *state)
{
    if (is_sorted(a))
        return ;
    else if (strategy == SIMPLE)
        simple_sort(a, b, state);
    else if (strategy == MEDIUM)
        medium_sort(a, b, state);
    else if (strategy == COMPLEX)
        complex_sort(a, b, state);
}

//just for testing and check what we get in the end
void    print_test(t_stack *a, int strategy, int bench)
{
    t_node  *ptr;
    double  disorder;

    if (!a->head)
    {
            ft_printf("The stack is empty!!\n");
            return ;
    }
    ptr = a->head;
    ft_printf("------------stack------------\n");
    while (ptr)
    {
        ft_printf("data = %d | index = %d\n", ptr->data, ptr->index);
        ptr = ptr->next;
    }
    ft_printf("------------stack------------\n");
    disorder = compute_disorder(a);
    printf("Discorder (%.2f) ==> %d%%\n", disorder, (int)(disorder * 100));
    if (strategy == 0)
        ft_printf("strategy ==> ADAPTIVE\n");
    else if (strategy == 1)
        ft_printf("strategy ==> SIMPLE\n");
    else if (strategy == 2)
        ft_printf("strategy ==> MEDIUM\n");
    else if (strategy == 3)
        ft_printf("strategy ==> COMPLEX\n");
    else
        ft_printf("strategy ==> none\n");
    if (bench)
        ft_printf("benchmark mode ==> true\n");
    else
        ft_printf("benchmark mode ==> false\n");
}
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