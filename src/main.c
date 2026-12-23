/*
** Coordinates argument parsing, state initialization, strategy execution,
** operation output, benchmark output, and resource cleanup.
*/

#include "push_swap.h"
// int main(int argc, char **argv)


int main(int argc, char **argv)
{
    t_push_swap state;
    t_input input;

    if (!print_parse_response(parse_arguments(argc, argv, &input)))
        return (0);
    state = construct_state(&input);
    if (state.strategy == STRATEGY_SIMPLE)
    {
        sort_simple(&state);
    }else if (state.strategy == STRATEGY_MEDIUM)
    {
        sort_medium(&state);
    }else if (state.strategy == STRATEGY_COMPLEX)
    {
        sort_adaptive(&state);
    }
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




// int i = 0;
//     printf("strat %u\n", state.strategy);
//     printf("bench %u\n", state.bench);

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
//     ra(&state);
//     ra(&state);
//     ra(&state);
//     sa(&state);
//     printf("-------\n");
//     node = state.a.top;
//     i = 0;
//     while (i < (int)state.a.size)
//     {
//         if (node)
//             printf("Node %d value: %d\n", i, node->value);
//         else
//             printf("Node %d is NULL\n", i);
//         node = node->next;
//         i++;
//     }
//     return (0);