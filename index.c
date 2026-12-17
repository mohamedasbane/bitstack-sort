/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   index.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: masbane <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/30 08:24:26 by masbane           #+#    #+#             */
/*   Updated: 2025/12/30 08:24:45 by masbane          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	*copy_array(t_stack *a)
{
	int	*arr;
	int	i;

	arr = malloc(sizeof(int) * a->size);
	if (!arr)
		error_exit(a, NULL, NULL);
	i = 0;
	while (i < a->size)
	{
		arr[i] = a->arr[i];
		i++;
	}
	return (arr);
}

static void	sort_array(int *arr, int size)
{
	int	i;
	int	j;
	int	tmp;

	i = 0;
	while (i < size - 1)
	{
		j = 0;
		while (j < size - i - 1)
		{
			if (arr[j] > arr[j + 1])
			{
				tmp = arr[j];
				arr[j] = arr[j + 1];
				arr[j + 1] = tmp;
			}
			j++;
		}
		i++;
	}
}

static void	apply_index(t_stack *a, int *sorted)
{
	int	i;
	int	j;

	i = 0;
	while (i < a->size)
	{
		j = 0;
		while (j < a->size)
		{
			if (a->arr[i] == sorted[j])
			{
				a->arr[i] = j;
				break ;
			}
			j++;
		}
		i++;
	}
}

void	index_stack(t_stack *a)
{
	int	*sorted;

	sorted = copy_array(a);
	sort_array(sorted, a->size);
	apply_index(a, sorted);
	free(sorted);
}
