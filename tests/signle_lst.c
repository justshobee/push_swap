#include "ft_printf.h"
#include "libft.h"

struct node
{
    int             data;
    struct node     *next;
};

typedef struct node node;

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


//Push top to the other stack (pa, pb)
void    push(node **src, node **dst)
{
    node    *next;
    node    *tmp;

    if (!dst || !src)
        exit(1);
    if (!*src)
        return ;
    next = (*src)->next;
    if (!*dst)
    {
        *dst = *src;
        (*src)->next = NULL;
        *src = next;
        return ;
    }
    tmp = *dst;
    *dst = *src;
    (*dst)->next = tmp;
    *src = next;
}
//Swap top two (sa, sb, ss) => O(1)
void    swap_stack(node **stack)
{
    node    *next;
    node     *prev;

    if (!stack || !*stack)
        exit(1);
    next = (*stack)->next;
    if (!next)
        return ;
    prev = *stack;
    *stack = next;
    prev->next = next->next;
    (*stack)->next = prev;
}

// Rotate top goes to bottom  (ra, rb, rr) => O(n)
void    rot_one(node **stack)
{
    node    *ptr;
    node    *tmp;

    if (!stack || !*stack)
        exit(1);
    if ((*stack)->next == NULL)
        return ;
    ptr = *stack;
    *stack = (*stack)->next;
    tmp = *stack;
    while (tmp->next)
        tmp = tmp->next;
    tmp->next = ptr;
    ptr->next = NULL;
}

// Reverse rotate (bottom goes to top) rra, rrb, rrr => O(n)
void    rrot_one(node **stack)
{
    node    *ptr;
    node    *tmp;

    if (!stack || !*stack)
        exit(1);
    if ((*stack)->next == NULL) 
        return ;
    tmp = *stack;
    while (tmp->next->next)
        tmp = tmp->next;
    ptr = tmp->next;
    tmp->next = NULL;
    ptr->next = *stack;
    *stack = ptr;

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
    // swap_stack(&stack);
    // rot_one(&a);
    push(&a, &b);
    push(&a, &b);
    print(a);
    print(b);
    clear(&a);
    clear(&b);
}