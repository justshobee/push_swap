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