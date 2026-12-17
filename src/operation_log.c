/*
** Stores executed operations and tracks total and per-operation counts.
** Provides memory ownership and cleanup for the operation log.
*/

#include "push_swap.h"

int     execute_operation(t_push_swap *state, t_operation operation)
{
    if (!state || operation < 0 || operation >= OP_COUNT)
        return (0);
    if (operation == OP_SA)
        sa(state);
    else if (operation == OP_SB)
        sb(state);
    else if (operation == OP_SS)
        ss(state);
    else if (operation == OP_PA)
        pa(state);
    else if (operation == OP_PB)
        pb(state);
    else if (operation == OP_RA)
        ra(state);
    else if (operation == OP_RB)
        rb(state);
    else if (operation == OP_RR)
        rr(state);
    else if (operation == OP_RRA)
        rra(state);
    else if (operation == OP_RRB)
        rrb(state);
    else if (operation == OP_RRR)
        rrr(state);
    else
        return (0);
    return (operation_log_push(&state->log, operation));
}

int     operation_log_push(t_operation_log *log, t_operation operation)
{
    t_operation	*new_items;
    size_t		new_capacity;

    if (!log || operation < 0 || operation >= OP_COUNT)
        return (0);
    if (log->size >= log->capacity)
    {
        new_capacity = (log->capacity == 0) ? 4 : log->capacity * 2;
        new_items = (t_operation *)realloc(log->items, new_capacity * sizeof(t_operation));
        if (!new_items)
            return (0);
        log->items = new_items;
        log->capacity = new_capacity;
    }
    log->items[log->size++] = operation;
    log->counts[operation]++;
    return (1);
}

void	operation_log_clear(t_operation_log *log)
{
    if (!log)
        return;
    free(log->items);
    log->items = NULL;
    log->size = 0;
    log->capacity = 0;
    for (size_t i = 0; i < OP_COUNT; i++)
        log->counts[i] = 0;
}