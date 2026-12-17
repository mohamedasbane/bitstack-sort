/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: masbane <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/02 13:39:45 by masbane           #+#    #+#             */
/*   Updated: 2026/01/02 13:40:39 by masbane          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	is_sorted(t_stack *stack)
{
	int	i;

	i = 0;
	while (i < stack->size - 1)
	{
		if (stack->arr[i] > stack->arr[i + 1])
			return (0);
		i++;
	}
	return (1);
}

// Returns POSITION of minimum, not value
int	find_min(t_stack *stack)
{
	int	i;
	int	min_index;

	if (stack->size == 0)
		return (0);
	min_index = 0;
	i = 1;
	while (i < stack->size)
	{
		if (stack->arr[i] < stack->arr[min_index])
			min_index = i;
		i++;
	}
	return (min_index);
}

int	find_max(t_stack *stack)
{
	int	i;
	int	max_index;

	if (stack->size == 0)
		return (0);
	max_index = 0;
	i = 1;
	while (i < stack->size)
	{
		if (stack->arr[i] > stack->arr[max_index])
			max_index = i;
		i++;
	}
	return (max_index);
}

int	max_bits(t_stack *stack)
{
	int	max;
	int	bits;

	max = stack->size - 1;
	bits = 0;
	while ((max >> bits) != 0)
		bits++;
	return (bits);
}
