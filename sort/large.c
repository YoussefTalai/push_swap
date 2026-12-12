/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_large.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ytalai <ytalai@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/17 13:58:10 by ytalai            #+#    #+#             */
/*   Updated: 2025/03/17 14:02:14 by ytalai           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

static void	push_chunks(t_stack **stack_a, t_stack **stack_b, int chunk_size)
{
	int	i;

	i = 0;
	while (*stack_a)
	{
		if ((*stack_a)->index <= i)
		{
			pb(stack_a, stack_b);
			i++;
		}
		else if ((*stack_a)->index <= (i + chunk_size))
		{
			pb(stack_a, stack_b);
			rb(stack_b);
			i++;
		}
		else
			ra(stack_a);
	}
}

void	move_max_to_top(t_stack **stack_b, int max_pos, int len)
{
	if (max_pos <= len / 2)
	{
		while (max_pos-- > 0)
			rb(stack_b);
	}
	else
	{
		while (max_pos++ < len)
			rrb(stack_b);
	}
}

void	push_back(t_stack **stack_a, t_stack **stack_b)
{
	int		len;
	int		max_pos;
	t_stack	*tmp;

	while (*stack_b)
	{
		len = stack_size(*stack_b);
		tmp = *stack_b;
		max_pos = 0;
		while (tmp)
		{
			if (tmp->index == len - 1)
				break ;
			tmp = tmp->next;
			max_pos++;
		}
		move_max_to_top(stack_b, max_pos, len);
		pa(stack_a, stack_b);
	}
}

void	sort_large_stack(t_stack **stack_a, t_stack **stack_b)
{
	int	chunk_size;

	chunk_size = get_chunk_size(stack_size(*stack_a));
	index_stack(stack_a);
	push_chunks(stack_a, stack_b, chunk_size);
	push_back(stack_a, stack_b);
}
