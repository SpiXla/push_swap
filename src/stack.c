/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aait-bih <aait-bih@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 01:37:58 by aait-bih          #+#    #+#             */
/*   Updated: 2026/12/23 13:41:09 by aait-bih         ###   ########.fr       */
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
    node->prev = NULL;
    stack->size--;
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
    node->prev = NULL;
    node->next = stack->top;
    if (stack->top)
        stack->top->prev = node;
    stack->top = node;
    stack->size++;
}

int		stack_build(t_stack *stack, const int *numbers, size_t count)
{
    t_node	*new_node;

    stack->top = NULL;
    stack->size = 0;
    while (count > 0)
    {
        new_node = create_node(numbers[count - 1]);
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

void	stack_clear(t_stack *stack)
{
    t_node	*current;
    t_node	*next;

    if (!stack)
        return;
    current = stack->top;
    while (current)
    {
        next = current->next;
        free(current);
        current = next;
    }
    stack->top = NULL;
    stack->size = 0;
}

t_node	*stack_at(t_stack *stack, size_t index)
{
    t_node	*current;
    size_t	i;

    if (!stack || index >= stack->size)
        return (NULL);
    current = stack->top;
    i = 0;
    while (current && i < index)
    {
        current = current->next;
        i++;
    }
    return (current);
}

int		stack_is_sorted(const t_stack *stack)
{
    t_node	*current;

    if (!stack || stack->size <= 1)
        return (1);
    current = stack->top;
    while (current && current->next)
    {
        if (current->value > current->next->value)
            return (0);
        current = current->next;
    }
    return (1);
}
