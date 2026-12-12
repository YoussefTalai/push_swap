/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   chunk_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ytalai <ytalai@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/17 13:51:01 by ytalai            #+#    #+#             */
/*   Updated: 2025/03/17 13:53:37 by ytalai           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

int	get_chunk_size(int len)
{
	if (len > 100)
		return (33);
	else
		return (16);
}

void	move_to_top(t_stack **stack, t_stack *node)
{
	int		pos;
	int		size;
	t_stack	*tmp;

	tmp = *stack;
	pos = 0;
	size = stack_size(*stack);
	while (tmp != node)
	{
		pos++;
		tmp = tmp->next;
	}
	if (pos <= size / 2)
	{
		while (*stack != node)
			ra(stack);
	}
	else
	{
		while (*stack != node)
			rra(stack);
	}
}
