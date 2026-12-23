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
    t_operation_node	*new_node;

    new_node = (t_operation_node *)malloc(sizeof(t_operation_node));
    if (!new_node)
        return (0);
    new_node->operation = operation;
    new_node->next = NULL;
    if (!log->head)
    {
        log->head = new_node;
        log->tail = new_node;
    }
    else 
    {
        log->tail->next = new_node;
        log->tail = new_node;
    }
    log->size++;
    return (1);
}

void	operation_log_clear(t_operation_log *log)
{
    t_operation_node	*current;
    t_operation_node	*next;

    current = log->head;
    while (current)
    {
        next = current->next;
        free(current);
        current = next;
    }
    free(log);
    log->head = NULL;
    log->tail = NULL;
    log->size = 0;
}