/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reverse_rotate.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: masbane <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/30 08:49:18 by masbane           #+#    #+#             */
/*   Updated: 2025/12/30 08:49:22 by masbane          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	rev_rotate_raw(t_stack *s)
{
	int	i;
	int	t;

	if (s->size < 2)
		return ;
	t = s->arr[s->size - 1];
	i = s->size - 1;
	while (i > 0)
	{
		s->arr[i] = s->arr[i - 1];
		i--;
	}
	s->arr[0] = t;
}

void	rra(t_stack *a)
{
	if (a->size < 2)
		return ;
	rev_rotate_raw(a);
	write(1, "rra\n", 4);
}

void	rrb(t_stack *b)
{
	if (b->size < 2)
		return ;
	rev_rotate_raw(b);
	write(1, "rrb\n", 4);
}
