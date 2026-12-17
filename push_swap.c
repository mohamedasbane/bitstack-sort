/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: masbane <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/30 08:30:40 by masbane           #+#    #+#             */
/*   Updated: 2025/12/30 08:30:55 by masbane          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	push_swap(int ac, char **av)
{
	t_stack	a;
	t_stack	b;

	a.arr = NULL;
	b.arr = NULL;
	parse_args(ac, av, &a);
	if (!is_sorted(&a))
	{
		index_stack(&a);
		init_stack(&b, a.size);
		b.size = 0;
		if (a.size <= 5)
			sort_small(&a, &b);
		else
			radix_sort(&a, &b);
	}
	free_stack(&a, &b);
}
