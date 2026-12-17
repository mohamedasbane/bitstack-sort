/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: masbane <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/30 08:50:08 by masbane           #+#    #+#             */
/*   Updated: 2025/12/30 08:50:24 by masbane          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	rotate_raw(t_stack *s)
{
	int	i;
	int	t;

	if (s->size < 2)
		return ;
	t = s->arr[0];
	i = 0;
	while (i < s->size - 1)
	{
		s->arr[i] = s->arr[i + 1];
		i++;
	}
	s->arr[s->size - 1] = t;
}

void	ra(t_stack *a)
{
	if (a->size < 2)
		return ;
	rotate_raw(a);
	write(1, "ra\n", 3);
}

void	rb(t_stack *b)
{
	if (b->size < 2)
		return ;
	rotate_raw(b);
	write(1, "rb\n", 3);
}
