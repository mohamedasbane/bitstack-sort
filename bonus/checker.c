/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: masbane <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/05 14:10:00 by masbane           #+#    #+#             */
/*   Updated: 2026/01/05 14:10:00 by masbane          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static int	ft_streq(const char *a, const char *b)
{
	int	i;

	i = 0;
	while (a[i] && b[i] && a[i] == b[i])
		i++;
	return (a[i] == '\0' && b[i] == '\0');
}

static int	exec_rot_op(const char *op, t_stack *a, t_stack *b)
{
	if (ft_streq(op, "ra"))
		rotate_raw(a);
	else if (ft_streq(op, "rb"))
		rotate_raw(b);
	else if (ft_streq(op, "rr"))
	{
		rotate_raw(a);
		rotate_raw(b);
	}
	else if (ft_streq(op, "rra"))
		rev_rotate_raw(a);
	else if (ft_streq(op, "rrb"))
		rev_rotate_raw(b);
	else if (ft_streq(op, "rrr"))
	{
		rev_rotate_raw(a);
		rev_rotate_raw(b);
	}
	else
		return (0);
	return (1);
}

static int	exec_op(const char *op, t_stack *a, t_stack *b)
{
	if (ft_streq(op, "sa"))
		swap_raw(a);
	else if (ft_streq(op, "sb"))
		swap_raw(b);
	else if (ft_streq(op, "ss"))
	{
		swap_raw(a);
		swap_raw(b);
	}
	else if (ft_streq(op, "pa"))
		push_raw(a, b);
	else if (ft_streq(op, "pb"))
		push_raw(b, a);
	else
		return (exec_rot_op(op, a, b));
	return (1);
}

static int	read_and_apply(t_stack *a, t_stack *b)
{
	char	buf[8];
	char	c;
	int		len;
	ssize_t	n;

	len = 0;
	n = read(0, &c, 1);
	while (n > 0)
	{
		if (c == '\n')
		{
			buf[len] = '\0';
			if (len == 0 || !exec_op(buf, a, b))
				return (0);
			len = 0;
		}
		else if (len < 7)
			buf[len++] = c;
		else
			return (0);
		n = read(0, &c, 1);
	}
	return (n == 0 && len == 0);
}

int	main(int argc, char **argv)
{
	t_stack	a;
	t_stack	b;

	if (argc < 2)
		return (0);
	a.arr = NULL;
	b.arr = NULL;
	parse_args(argc, argv, &a);
	init_stack(&b, a.size);
	b.size = 0;
	if (!read_and_apply(&a, &b))
		error_exit(&a, &b, NULL);
	if (is_sorted(&a) && b.size == 0)
		write(1, "OK\n", 3);
	else
		write(1, "KO\n", 3);
	free_stack(&a, &b);
	return (0);
}
