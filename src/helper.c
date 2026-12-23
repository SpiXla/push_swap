/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helper.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aait-bih <aait-bih@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 13:11:00 by aait-bih          #+#    #+#             */
/*   Updated: 2026/12/23 17:08:10 by aait-bih         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"


t_push_swap construct_state(t_input *input)
{
    t_push_swap state;
    t_operation_log log;
    
    stack_build(&state.a, input->values, input->count);
    stack_build(&state.b, NULL, 0);
    log.head = NULL;
    log.tail = NULL;
    log.size = 0;
    state.log = log;
    state.disorder = compute_disorder(state.a);
    state.bench = input->bench;
    state.strategy = input->strategy;
    if (state.strategy == STRATEGY_ADAPTIVE)
    {
        if (state.disorder < 0.2)
            state.strategy = STRATEGY_SIMPLE;
        else if (state.disorder < 0.5)
            state.strategy = STRATEGY_MEDIUM;
        else
            state.strategy = STRATEGY_COMPLEX;
    }
    printf("disorder: %f strategy: %d\n",state.disorder, state.strategy);
    return (state);
}

int print_parse_response(int parse_response)
{

    if (parse_response == PARSE_OK)
    {
        return (1);
    }else if (parse_response == PARSE_NO_INPUT)
    {
        write(2, "Error: Please enter an input!\n", 30);
    }
    else if (parse_response == PARSE_INVALID_INPUT)
    {
        write(2, "Error: Invalid input!\n", 22);
    }else if (parse_response == PARSE_MEMORY_ERROR)
    {
        write(2, "Error: Memory allocation failed!\n", 33);
    }
    return (0);
}
