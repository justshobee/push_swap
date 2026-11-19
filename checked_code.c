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
	return (tmp);
}

void	ft_stack_add_front(t_stack *s, t_node *newlst)
{

    if (s->head == NULL)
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

int stack_add_back(t_stack *s, int val)
{
    t_node  *tmp;

    tmp = ft_node_new(val);
    if (!tmp)
        return (0);
    ft_stack_add_front(s, tmp);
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
            if (ft_atoi_safe(list[i], &val) == 1 || !stack_add_back(s, val))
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

void    adaptive_choice(double disorder, int *strategy)
{
    if (disorder < 0.2)
        *strategy = SIMPLE;
    else if (disorder >= 0.2 && disorder < 0.5)
        *strategy = MEDIUM;
    else if (disorder >= 0.5)
        *strategy = COMPLEX;
}