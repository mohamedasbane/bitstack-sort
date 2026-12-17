/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   radix.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: masbane <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/30 08:48:02 by masbane           #+#    #+#             */
/*   Updated: 2025/12/30 08:48:08 by masbane          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	radix_sort(t_stack *a, t_stack *b)
{
	int	i;
	int	j;
	int	bits;
	int	size;

	bits = max_bits(a);
	i = 0;
	while (i < bits && !is_sorted(a))
	{
		j = 0;
		size = a->size;
		while (j++ < size)
		{
			if ((a->arr[0] >> i) & 1)
				ra(a);
			else
				pb(a, b);
		}
		while (b->size)
			pa(a, b);
		i++;
	}
}
