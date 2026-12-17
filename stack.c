/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: masbane <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/30 09:09:32 by masbane           #+#    #+#             */
/*   Updated: 2025/12/30 09:09:43 by masbane          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	init_stack(t_stack *s, int size)
{
	s->size = size;
	s->arr = malloc(sizeof(int) * size);
	if (!s->arr)
	{
		write(2, "Error\n", 6);
		exit(1);
	}
}

void	free_stack(t_stack *a, t_stack *b)
{
	if (a && a->arr)
		free(a->arr);
	if (b && b->arr)
		free(b->arr);
}

void	error_exit(t_stack *a, t_stack *b, char **split)
{
	write(2, "Error\n", 6);
	if (split)
		free_split(split);
	free_stack(a, b);
	exit(1);
}

void	free_split(char **split)
{
	int	i;

	if (!split)
		return ;
	i = 0;
	while (split[i])
		free(split[i++]);
	free(split);
}
