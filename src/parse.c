/*
** Parses and validates stack values, strategy options, and --bench.
** The caller reports errors using the returned status.
*/
#include "push_swap.h"
#include <stdlib.h>
#include <limits.h>

static int	parse_int(const char *str, int *result)
{
	long long	nb;
	int		sign;
	int		i;

	nb = 0;
	sign = 1;
	i = 0;
	if (str[i] == '-')
		sign = -1;
	if (str[i] == '-' || str[i] == '+')
		i++;
	if (str[i] == '\0')
		return (0);
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		nb = nb * 10 + (str[i] - '0');
		if (nb * sign > INT_MAX || nb * sign < INT_MIN)
			return (0);
		i++;
	}
	*result = (int)(nb * sign);
	return (1);
}

static int	has_duplicate(const int *values, size_t count)
{
	size_t	i;
	size_t	j;

	i = 0;
	while (i < count)
	{
		j = i + 1;
		while (j < count)
		{
			if (values[i] == values[j])
				return (1);
			j++;
		}
		i++;
	}
	return (0);
}

static int	same(const char *a, const char *b)
{
	int	i;

	i = 0;
	while (a[i] && a[i] == b[i])
		i++;
	return (a[i] == b[i]);
}
static int	parse_option(const char *arg, t_input *input, int *selected)
{
	if (same(arg, "--bench"))
	{
		input->bench = 1;
		return (1);
	}
	if (*selected)
		return (0);
	if (same(arg, "--simple"))
		input->strategy = STRATEGY_SIMPLE;
	else if (same(arg, "--medium"))
		input->strategy = STRATEGY_MEDIUM;
	else if (same(arg, "--complex"))
		input->strategy = STRATEGY_COMPLEX;
	else if (same(arg, "--adaptive"))
		input->strategy = STRATEGY_ADAPTIVE;
	else
		return (0);
	*selected = 1;
	return (1);
}

void	input_destroy(t_input *input)
{
	free(input->values);
	input->values = NULL;
	input->count = 0;
}

static int	read_arguments(int argc, char **argv, t_input *input)
{
	int	i;
	int	selected_strategie;

	selected_strategie = 0;
	i = 1;
	while (i < argc)
	{
		if (argv[i][0] == '-' && argv[i][1] == '-')
		{
			if (!parse_option(argv[i], input, &selected_strategie))
				return (0);
		}
		else
		{
			if (!parse_int(argv[i], &input->values[input->count]))
				return (0);
			input->count++;
		}
		i++;
	}
	return (!has_duplicate(input->values, input->count));
}

t_parse_status	parse_arguments(int argc, char **argv, t_input *input)
{
	input->values = NULL;
	input->count = 0;
	input->strategy = STRATEGY_ADAPTIVE;
	input->bench = 0;
	if (argc <= 1)
		return (PARSE_NO_INPUT);
	input->values = malloc(sizeof(int) * (argc - 1));
	if (!input->values)
		return (PARSE_MEMORY_ERROR);
	if (!read_arguments(argc, argv, input))
	{
		input_destroy(input);
		return (PARSE_INVALID_INPUT);
	}
	if (!input->count)
	{
		input_destroy(input);
		return (PARSE_NO_INPUT);
	}
	return (PARSE_OK);
}
