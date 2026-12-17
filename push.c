/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: masbane <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/30 08:25:48 by masbane           #+#    #+#             */
/*   Updated: 2025/12/30 08:26:50 by masbane          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	push_raw(t_stack *dst, t_stack *src)
{
	int	i;

	if (src->size == 0)
		return ;
	i = dst->size;
	while (i > 0)
	{
		dst->arr[i] = dst->arr[i - 1];
		i--;
	}
	dst->arr[0] = src->arr[0];
	dst->size++;
	i = 0;
	while (i < src->size - 1)
	{
		src->arr[i] = src->arr[i + 1];
		i++;
	}
	src->size--;
}

void	pb(t_stack *a, t_stack *b)
{
	if (a->size == 0)
		return ;
	push_raw(b, a);
	write(1, "pb\n", 3);
}

void	pa(t_stack *a, t_stack *b)
{
	if (b->size == 0)
		return ;
	push_raw(a, b);
	write(1, "pa\n", 3);
}
