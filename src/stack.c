/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aait-bih <aait-bih@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 01:37:58 by aait-bih          #+#    #+#             */
/*   Updated: 2026/12/08 01:58:23 by aait-bih         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** Implements stack construction, indexed access, sorted checks, and cleanup
** for the linked-list stack representation.
*/

#include "push_swap.h"

static t_node	*create_node(int value)
{
    t_node	*node;

    node = (t_node *)malloc(sizeof(t_node));
    if (!node)
        return (NULL);
    node->value = value;
    node->next = NULL;
    node->prev = NULL;
    return (node);
}

t_node  *_pop(t_stack *stack)
{
    t_node	*node;
    
    if (!stack || !stack->top)
        return (NULL);
    node = stack->top;
    stack->top = node->next;
    if (stack->top)
        stack->top->prev = NULL;
    node->next = NULL;
    return (node);
}

t_node  *_peek(t_stack *stack)
{
    if (!stack || !stack->top)
        return (NULL);
    return (stack->top);
}

void    _push(t_stack *stack, t_node *node)
{
    if (!stack || !node)
        return;
    node->next = stack->top;
    if (stack->top)
        stack->top->prev = node;
    stack->top = node;
    stack->size++;
}

int		stack_build(t_stack *stack, const int *values, size_t count)
{
    t_node	*new_node;

    stack->top = NULL;
    stack->size = 0;
    while (count > 0)
    {
        new_node = create_node(values[count - 1]);
        if (!new_node)
        {
            stack_clear(stack);
            return (0);
        }
        _push(stack, new_node);
        count--;
    }
    return (1);
}

void	stack_clear(t_stack *stack);
t_node	*stack_at(t_stack *stack, size_t index);
int		stack_is_sorted(const t_stack *stack);

