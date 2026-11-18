//Swap top two (sa, sb, ss) => O(1)
void    swap(node **stack)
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