/*
** Shared declarations for push_swap state, parsing, stacks, operations,
** sorting strategies, and output reporting.
*/
#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stddef.h>
# include <stdlib.h>
# include <unistd.h>
#include <stdio.h>


typedef enum e_strategy
{
	STRATEGY_ADAPTIVE,
	STRATEGY_SIMPLE,
	STRATEGY_MEDIUM,
	STRATEGY_COMPLEX
}	t_strategy;

typedef enum e_operation
{
	OP_SA,
	OP_SB,
	OP_SS,
	OP_PA,
	OP_PB,
	OP_RA,
	OP_RB,
	OP_RR,
	OP_RRA,
	OP_RRB,
	OP_RRR,
	OP_COUNT
}	t_operation;

typedef struct s_node
{
	int				value;
	struct s_node	*next;
	struct s_node	*prev;
}	t_node;

typedef struct s_stack
{
	t_node	*top;
	size_t	size;
}	t_stack;

typedef struct s_operation_node
{
    t_operation				operation;
    struct s_operation_node	*next;
}	t_operation_node;

typedef struct s_operation_log
{
    t_operation_node	*head;
    t_operation_node	*tail;
    size_t				size;
}	t_operation_log;
typedef struct s_input
{
	int			*values;
	size_t		count;
	t_strategy	strategy;
	int			bench;
}	t_input;

typedef struct s_push_swap
{
	t_stack			a;
	t_stack			b;
	t_operation_log	log;
	t_strategy		strategy;
	double			disorder;
	int				bench;
}	t_push_swap;

typedef enum e_parse_status
{
	PARSE_OK,
	PARSE_NO_INPUT,
	PARSE_INVALID_INPUT,
	PARSE_MEMORY_ERROR
}	t_parse_status;

int print_parse_response(int parse_response);
t_push_swap construct_state(t_input *input);

t_parse_status	parse_arguments(int argc, char **argv, t_input *input);
void			input_destroy(t_input *input);

int				stack_build(t_stack *stack, const int *values, size_t count);
void			stack_clear(t_stack *stack);
t_node			*stack_at(t_stack *stack, size_t index);
int				stack_is_sorted(const t_stack *stack);

t_node			*_pop(t_stack *stack);
t_node			*_peek(t_stack *stack);
void			 _push(t_stack *stack, t_node *node);


double			calculate_disorder(const t_stack *stack);

int				operation_log_push(t_operation_log *log,
					t_operation operation);
void			operation_log_clear(t_operation_log *log);
int				execute_operation(t_push_swap *state,
					t_operation operation);
void			sa(t_push_swap *state);
void			sb(t_push_swap *state);
void			ss(t_push_swap *state);
void			pa(t_push_swap *state);
void			pb(t_push_swap *state);
void			ra(t_push_swap *state);
void			rb(t_push_swap *state);
void			rr(t_push_swap *state);
void			rra(t_push_swap *state);
void			rrb(t_push_swap *state);
void			rrr(t_push_swap *state);

double    compute_disorder(t_stack a);

t_strategy		select_strategy(t_strategy requested, double disorder,
					size_t size);
const char		*strategy_name(t_strategy strategy);
const char		*strategy_complexity(t_strategy strategy);
int				run_strategy(t_push_swap *state);
int				sort_simple(t_push_swap *state);
int				sort_medium(t_push_swap *state);
int				sort_complex(t_push_swap *state);
int				sort_adaptive(t_push_swap *state);
int				sort_small(t_push_swap *state);

int				write_operations(const t_operation_log *log);
int				write_benchmark(const t_push_swap *state);

#endif