/*
** Coordinates argument parsing, state initialization, strategy execution,
** operation output, benchmark output, and resource cleanup.
*/

#include "../include/push_swap.h"
#include <stdio.h>
// int main(int argc, char **argv)

t_parse_status	parse_arguments(int argc, char **argv, t_input *input)
{
    (void)argc;
    (void)argv;
    (void)input;
    return (PARSE_NO_INPUT);
}

int main(int argc, char **argv)
{
    t_push_swap state;
    t_input input;

    if (!print_parse_response(parse_arguments(argc, argv, &input)))
        return (0);
    state = construct_state(&input);
    
    return (0);
}


// int main(void)
// {
//     t_input		*input;
//     t_stack		stack_a;
//     t_push_swap        state;

//     input = (t_input *)malloc(sizeof(t_input));
//     input->values = (int *)malloc(sizeof(int) * (5));
//     input->values[0] = 3;
//     input->values[1] = 2;
//     input->values[2] = 1;
//     input->values[3] = 5;
//     input->values[4] = 4;
//     input->count = 5;
   
//     stack_build(&stack_a, input->values, input->count);
  
//     state.a = stack_a;
//     int i = 0;
//     t_node *node = state.a.top;
//     while (i < (int)state.a.size)
//     {
//         if (node)
//             printf("Node %d value: %d\n", i, node->value);
//         else
//             printf("Node %d is NULL\n", i);
//         node = node->next;
//         i++;
//     }
//     printf("Executing sa operation...\n");
//     ra(&state);
//     _pop(&state.a);
//     i = 0;
//     node = state.a.top;
//     while (i < (int)state.a.size)
//     {
//         if (node)
//             printf("Node %d value: %d\n", i, node->value);
//         else
//             printf("Node %d is NULL\n", i);
//         node = node->next;
//         i++;
//     }
//     printf("test\n");
//     free(input->values);
//     free(input);
//     return (0);
// }