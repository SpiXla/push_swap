/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helper.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aait-bih <aait-bih@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 13:11:00 by aait-bih          #+#    #+#             */
/*   Updated: 2026/12/23 13:49:43 by aait-bih         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"


int ft_strlen(char *s)
{
    int res;
    res = 0;
    while (*s)
    {
        res++;
        s++;
    }
    return (res);
}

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
    state.strategy = input->strategy;
    state.bench = 0;
    state.disorder = 0;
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
