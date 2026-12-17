/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: masbane <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/30 08:33:23 by masbane           #+#    #+#             */
/*   Updated: 2025/12/30 08:34:41 by masbane          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdlib.h>
# include <unistd.h>

typedef struct s_stack
{
	int	*arr;
	int	size;
}	t_stack;

void	push_swap(int ac, char **av);
void	parse_args(int ac, char **av, t_stack *a);
void	error_exit(t_stack *a, t_stack *b, char **split);
void	init_stack(t_stack *s, int size);
void	free_stack(t_stack *a, t_stack *b);

int		is_sorted(t_stack *a);
int		find_min(t_stack *a);
int		find_max(t_stack *a);
int		max_bits(t_stack *a);

void	swap_raw(t_stack *s);
void	push_raw(t_stack *dst, t_stack *src);
void	rotate_raw(t_stack *s);
void	rev_rotate_raw(t_stack *s);

void	sa(t_stack *a);
void	sb(t_stack *b);
void	ss(t_stack *a, t_stack *b);
void	pa(t_stack *a, t_stack *b);
void	pb(t_stack *a, t_stack *b);
void	ra(t_stack *a);
void	rb(t_stack *b);
void	rr(t_stack *a, t_stack *b);
void	rra(t_stack *a);
void	rrb(t_stack *b);
void	rrr(t_stack *a, t_stack *b);

void	sort_small(t_stack *a, t_stack *b);
void	radix_sort(t_stack *a, t_stack *b);

char	**ft_split_spaces(const char *s);
void	free_split(char **split);
long	ft_atoi(const char *s, int *error);

void	index_stack(t_stack *a);

#endif
