

node    *crt_node(int data)
{
    node    *ptr;

    ptr = malloc(sizeof(node));
    if (!ptr)
        exit(1);
    ptr->data = data;
    ptr->next = NULL;
    return (ptr);
}

void    psh(node **stack, int data)
{
    node    *ptr;

    if (!stack)
        exit(1);
    ptr = crt_node(data);
    if (!*stack)
    {
        *stack = ptr;
        return ;
    }
    ptr->next = *stack;
    *stack = ptr;
}

int     pop(node **stack)
{
    node    *next;
    int     val;

    if (!stack || !*stack)
        exit(1);
    val = (*stack)->data;
    next = (*stack)->next;
    free(*stack);
    *stack = next;
    return (val);
}

int     peek(node *stack)
{
    if (!stack)
        exit(1);
    return(stack->data);
}

int     isempty(node *stack)
{
    if (!stack)
        return (1);
    return (0);
}

void    print(node *stack)
{
    if (!stack)
    {
        ft_printf("The stack is empty!!\n");
        return ;
    }
    ft_printf("The stack : \n");
    while (stack)
    {
        ft_printf("%d ", stack->data);
        stack = stack->next;
    }
    ft_printf("\n");
}

void    clear(node **stack)
{
    if (!stack || !*stack)
        exit(1);
    while (*stack)
        pop(stack);
}


int main(int size, char **s)
{
    node    *a;
    node    *b;
    int     i;

    a = NULL;
    b = NULL;
    if (size < 2)
        return (0);
    i = 1;
    while (i < size)
    {
        psh(&a, ft_atoi(s[i]));
        i++;
    }
    print(a);
    // swap(&stack);
    // rotate(&a);
    push(&a, &b);
    push(&a, &b);
    print(a);
    print(b);
    clear(&a);
    clear(&b);
}