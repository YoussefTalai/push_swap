/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ytalai <ytalai@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/19 14:38:22 by ytalai            #+#    #+#             */
/*   Updated: 2025/03/19 14:38:34 by ytalai           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <limits.h>
# include <unistd.h>
# include <stdlib.h>
# include <stdio.h>

typedef struct s_stack
{
	int				value;
	int				index;
	struct s_stack	*next;
}	t_stack;
int		parse_args(int argc, char **argv, t_stack **stack_a);
void	free_array(char **arr);
void	add_node(t_stack **stack, int value);
void	stack_clear(t_stack **stack);
int		stack_size(t_stack *stack);
int		valid_stack(t_stack *stack);
int		get_chunk_size(int size);
void	index_stack(t_stack **stack);
void	sa(t_stack **stack_ab);
void	pa(t_stack **a, t_stack **b);
void	pb(t_stack **a, t_stack **b);
void	ra(t_stack **stack_a);
void	rb(t_stack **stack_b);
void	rra(t_stack **stack_a);
void	rrb(t_stack **stack_b);
void	sort_two(t_stack **stack_a);
void	sort_three(t_stack **stack_a);
void	sort_four_or_five(t_stack **stack_a, t_stack **stack_b);
void	move_to_top(t_stack **stack, t_stack *node);
void	sort_large_stack(t_stack **stack_a, t_stack **stack_b);
void	sort_stack(t_stack **stack_a, t_stack **stack_b);
int		ft_atoi(const char *str, int *error);
char	**ft_split(const char *s, char c);

#endif