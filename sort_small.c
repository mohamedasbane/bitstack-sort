/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_small.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: masbane <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/30 08:52:40 by masbane           #+#    #+#             */
/*   Updated: 2025/12/30 09:01:01 by masbane          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	sort_3(t_stack *a)
{
	int	x;
	int	y;
	int	z;

	x = a->arr[0];
	y = a->arr[1];
	z = a->arr[2];
	if (x > y && y < z && x < z)
		sa(a);
	else if (x > y && y > z)
	{
		sa(a);
		rra(a);
	}
	else if (x > y && y < z && x > z)
		ra(a);
	else if (x < y && y > z && x < z)
	{
		sa(a);
		ra(a);
	}
	else if (x < y && y > z && x > z)
		rra(a);
}

/* Handle stacks of size 2 or 3 */
static void	sort_small_3_or_less(t_stack *a)
{
	if (a->size == 2 && a->arr[0] > a->arr[1])
		sa(a);
	else if (a->size == 3)
		sort_3(a);
}

/* Move the minimum element in 'a' to top and push it to 'b' */
static void	move_min_to_b(t_stack *a, t_stack *b)
{
	int	pos;

	pos = find_min(a);
	if (pos <= a->size / 2)
	{
		while (pos-- > 0)
			ra(a);
	}
	else
	{
		while (pos++ < a->size)
			rra(a);
	}
	pb(a, b);
}

/* Main function for stacks of size 2–5 */
void	sort_small(t_stack *a, t_stack *b)
{
	if (a->size <= 3)
	{
		sort_small_3_or_less(a);
		return ;
	}
	while (a->size > 3)
		move_min_to_b(a, b);
	sort_small_3_or_less(a);
	while (b->size)
		pa(a, b);
}
