/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   indexing.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ytalai <ytalai@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/17 13:53:47 by ytalai            #+#    #+#             */
/*   Updated: 2025/03/19 02:34:45 by ytalai           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

void	index_stack(t_stack **stack)
{
	t_stack		*tmp;
	t_stack		*cmp;
	int			index;

	tmp = *stack;
	while (tmp)
	{
		cmp = *stack;
		index = 0;
		while (cmp)
		{
			if (tmp->value > cmp->value)
				index++;
			cmp = cmp->next;
		}
		tmp->index = index;
		tmp = tmp->next;
	}
}
