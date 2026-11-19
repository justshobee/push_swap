// **Parse Input Arguments**: Support both standard argument lists (`./push_swap 2 1 3`)
//  and single string arguments containing spaces (`./push_swap "2 1 3"`).

// ./push_swap "2 1 3"
// ./push_swap 2 1 3

void    parse_args(int size, char **args, node **stack)
{
    int     i;
    
    if (size < 2)
    {
        ft_printf("Argument not valid!!\n");
        return ;
    }
    i = 1;
    while (i < size)
    {
        ft_lstadd_front(stack, ft_lstnew())
    }

}

int main(int size, char **args)
{
    if (size > 1)
    {
        
    }
}
