/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operations.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aait-bih <aait-bih@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 17:53:51 by aait-bih          #+#    #+#             */
/*   Updated: 2026/12/02 17:53:53 by aait-bih         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** Implements sa, sb, ss, pa, pb, ra, rb, rr, rra, rrb, and rrr.
** Each primitive operation updates stacks and records itself in the log.
*/

#include "push_swap.h"
#include <stdio.h>

void			sa(t_push_swap *state)
{
    t_node	*first;
    t_node	*second;

    if (!state || state->a.size < 2)
        return;
    first = _pop(&state->a);
    second = _pop(&state->a);
    _push(&state->a, first);
    _push(&state->a, second);
    
}

void			sb(t_push_swap *state)
{
    t_node	*first;
    t_node	*second;

    if (!state || state->b.size < 2)
        return;
    
    first = _pop(&state->b);
    second = _pop(&state->b);
    _push(&state->b, first);
    _push(&state->b, second);
}

void			ss(t_push_swap *state)
{
    sa(state);
    sb(state);
}

void			pa(t_push_swap *state)
{
    t_node	*node;

    if (!state || state->b.size == 0)
        return;
    node = _pop(&state->b);
    _push(&state->a, node);
}

void			pb(t_push_swap *state)
{
    t_node	*node;

    if (!state || state->a.size == 0)
        return;
    node = _pop(&state->a);
    _push(&state->b, node);
}

void	ra(t_push_swap *state)
{
    t_node	*first;
    t_node	*last;

    if (!state || state->a.size < 2)
        return;
    if (state->a.size == 2)
    {
        sa(state);
        return;
    }
    first = _pop(&state->a);
    last = stack_at(&state->a, state->a.size - 1);
    if (last)
        last->next = first;
    first->prev = last;
    state->a.size++;
}

void	rb(t_push_swap *state)
{
    t_node	*first;
    t_node	*last;

    if (!state || state->b.size < 2)
        return;
    if (state->b.size == 2)
    {
        sb(state);
        return;
    }
    first = _pop(&state->b);
    last = stack_at(&state->b, state->b.size - 1);
    if (last)
        last->next = first;
    first->prev = last;
    state->b.size++;
}

void    rr(t_push_swap *state)
{
    ra(state);
    rb(state);
}

void    rra(t_push_swap *state)
{
    t_node	*last;
    t_node	*before_last;

    if (!state || state->a.size < 2)
        return;
    if (state->a.size == 2)
    {
        sa(state);
        return;
    }
    last = stack_at(&state->a, state->a.size - 1);
    before_last = last->prev;
    if (before_last)
        before_last->next = NULL;
    last->prev = NULL;
    last->next = state->a.top;
    if (state->a.top)
        state->a.top->prev = last;
    state->a.top = last;
}

void    rrb(t_push_swap *state)
{
    t_node	*last;
    t_node	*before_last;

    if (!state || state->b.size < 2)
        return;
    if (state->b.size == 2)
    {
        sb(state);
        return;
    }
    last = stack_at(&state->b, state->b.size - 1);
    before_last = last->prev;
    if (before_last)
        before_last->next = NULL;
    last->prev = NULL;
    last->next = state->b.top;
    if (state->b.top)
        state->b.top->prev = last;
    state->b.top = last;
}

void    rrr(t_push_swap *state)
{
    rra(state);
    rrb(state);
}