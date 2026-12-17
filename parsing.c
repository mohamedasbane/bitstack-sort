/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: masbane <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/30 08:29:39 by masbane           #+#    #+#             */
/*   Updated: 2025/12/30 08:29:44 by masbane          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	check_duplicates(t_stack *a)
{
	int	i;
	int	j;

	i = 0;
	while (i < a->size)
	{
		j = i + 1;
		while (j < a->size)
		{
			if (a->arr[i] == a->arr[j])
				error_exit(a, NULL, NULL);
			j++;
		}
		i++;
	}
}

static int	count_numbers(int argc, char **argv)
{
	int		total;
	int		i;
	char	**nums;
	int		j;

	total = 0;
	i = 1;
	while (i < argc)
	{
		nums = ft_split_spaces(argv[i]);
		if (!nums)
			return (-1);
		j = 0;
		while (nums[j])
			j++;
		free_split(nums);
		if (j == 0)
			return (-1);
		total += j;
		i++;
	}
	return (total);
}

static void	parse_one_arg(char *arg, t_stack *a, int *index)
{
	char	**nums;
	int		j;
	int		error;
	long	num;

	nums = ft_split_spaces(arg);
	if (!nums)
		error_exit(a, NULL, NULL);
	j = 0;
	while (nums[j])
	{
		error = 0;
		num = ft_atoi(nums[j], &error);
		if (error)
		{
			free_split(nums);
			error_exit(a, NULL, NULL);
		}
		a->arr[(*index)++] = (int)num;
		j++;
	}
	free_split(nums);
}

void	parse_args(int argc, char **argv, t_stack *a)
{
	int		i;
	int		total;

	total = count_numbers(argc, argv);
	if (total <= 0)
		error_exit(a, NULL, NULL);
	init_stack(a, total);
	i = 1;
	total = 0;
	while (i < argc)
	{
		parse_one_arg(argv[i], a, &total);
		i++;
	}
	check_duplicates(a);
}
