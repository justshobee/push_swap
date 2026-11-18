#include "push_swap.h"

void    exit_error(t_stack *a, char **list)
{
    if (a->head)
        ft_stack_clear(a);
    if (list)
        free_list(list);
    write(2, "Error\\n", 6);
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

int check_flag(char *s)
{
    if (ft_strncmp(s, "adaptive", ft_strlen("adaptive") + 1) == 0)
        return (SIMPLE);
    else if (ft_strncmp(s, "simple", ft_strlen("simple") + 1) == 0)
        return (SIMPLE);
    else if (ft_strncmp(s, "medium", ft_strlen("medium") + 1) == 0)
        return (MEDIUM);
    else if (ft_strncmp(s, "complex", ft_strlen("complex" + 1)) == 0)
        return (COMPLEX);
    else if (ft_strncmp(s, "bench", ft_strlen("bench")) + 1 == 0)   
        return (BENCH);
    else
        return (-1);
}

void    free_list(char **list)
{
    int     i;

    i = 0;
    while (list[i])
    {
        free(list[i]);
        i++;
    }
    free(list);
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
        return (0);
    }
    else
    {
        if (-res < -(INT_MIN + digit) / 10)
            return (1);
        return (0);
    }
}

int ft_atoi_safe(char *s, int *out)
{
    long    res;
    int     sign;
    int     i;

    i = 0;
    res = 0;
    sign =  1;
    if (s[i] == '-' || s[i] == '+')
    {
        if (s[i] == '-')
            sign = -sign;
        i++;
    }
    while (ft_isdigit(s[i]))
    {
        if (check_overflow(res, s[i] - '0', sign))
            return (0);
        res = res * 10 + (s[i++] - '0');
    }*out = res * sign;
    return (1);
}

void    take_token(t_stack *s, char **list, int *trategy, int *bench)
{
    int i;
    long val;

    i = 0;
    while (list[i])
    {
        if (is_start_minus(list[i]))
        {
            val = check_flag(list[i] + 2);
            if (val == -1)
                exit_error(s, list);
            else if (val == 42)
                *bench = 1;
            else
                *strategy = val;
        } else if (is_valid_int(list[i]))
        {
            val = ft_atoi_safe(list[i]);
            if (val < INT_MIN || val > INT_MAX)
                exit_error(s, list);
            if (stack_add_back(s, val) == 0)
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

int     main(int size, char **args)
{
    t_stack     a;
    t_stack     b;
    int     strategy;
    int     bench;
    int     i;
    char    **list;

    if (size < 2)
        return (0);
    i = 1;
    a.head = NULL;
    a.tail = NULL;
    a.size = 0;
    b.head = NULL;
    b.tail = NULL;
    b.size = 0;
    strategy = ADAPTIVE;
    while (i < size)
    {
        list = ft_split(args[i], ' ');
        if (!list)
            exit_error();
        take_token(&a, list, &strategy, &bench);
        i++;
    }
    if (a.size == 0)
        return (0);
    if (has_duplicates(&a) == 0)
        exit_error(a, NULL);
    //parsing ok now lets move to next pipeline
}