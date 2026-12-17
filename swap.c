/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: masbane <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/30 09:10:17 by masbane           #+#    #+#             */
/*   Updated: 2025/12/30 09:10:45 by masbane          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	swap_raw(t_stack *s)
{
	int	t;

	if (s->size < 2)
		return ;
	t = s->arr[0];
	s->arr[0] = s->arr[1];
	s->arr[1] = t;
}

void	sa(t_stack *a)
{
	if (a->size < 2)
		return ;
	swap_raw(a);
	write(1, "sa\n", 3);
}

void	sb(t_stack *b)
{
	if (b->size < 2)
		return ;
	swap_raw(b);
	write(1, "sb\n", 3);
}
