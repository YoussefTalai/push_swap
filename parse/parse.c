/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ytalai <ytalai@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/17 14:17:54 by ytalai            #+#    #+#             */
/*   Updated: 2025/03/19 02:11:04 by ytalai           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

static	int	process_numbers(char *str, t_stack **stack_a)
{
	long	num;
	int		error;
	char	*original_str;

	original_str = str;
	if (!str || !*str)
		return (0);
	if (*str == '-' || *str == '+')
		str++;
	if (!*str)
		return (0);
	while (*str)
	{
		if (!(*str >= '0' && *str <= '9'))
			return (0);
		str++;
	}
	num = ft_atoi(original_str, &error);
	if (!error)
		return (0);
	add_node(stack_a, (int)num);
	return (1);
}

static int	process_argument(char *arg, t_stack **stack_a)
{
	char	**arr;
	int		success;
	int		i;

	if (arg[0] == '\0')
		return (0);
	arr = ft_split(arg, ' ');
	if (!arr || !arr[0])
		return (free_array(arr), arr = NULL, 0);
	i = 0;
	while (arr[i])
	{
		success = process_numbers(arr[i], stack_a);
		if (!success)
		{
			free_array(arr);
			return (0);
		}
		i++;
	}
	free_array(arr);
	return (1);
}

static int	check_double(t_stack *stack)
{
	t_stack	*current;
	t_stack	*run;

	current = stack;
	while (current)
	{
		run = current->next;
		while (run)
		{
			if (current->value == run->value)
				return (1);
			run = run->next;
		}
		current = current->next;
	}
	return (0);
}

int	parse_args(int ac, char **av, t_stack **stack_a)
{
	int		i;
	int		success;

	i = 1;
	while (i < ac)
	{
		success = process_argument(av[i], stack_a);
		if (!success)
			return (stack_clear(stack_a), 0);
		i++;
	}
	if (!valid_stack(*stack_a))
		return (stack_clear(stack_a), 0);
	if (check_double(*stack_a))
		return (stack_clear(stack_a), 0);
	return (1);
}
