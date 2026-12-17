/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   atoi.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: masbane <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/05 13:53:37 by masbane           #+#    #+#             */
/*   Updated: 2026/01/05 13:53:43 by masbane          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	ft_get_sign(const char *s, int *i)
{
	int	sign;

	sign = 1;
	*i = 0;
	while (s[*i] == ' ' || s[*i] == '\t')
		(*i)++;
	if (s[*i] == '\0')
		return (0);
	if (s[*i] == '+' || s[*i] == '-')
	{
		if (s[*i] == '-')
			sign = -1;
		*i += 1;
		if (s[*i] == '\0')
			return (0);
	}
	return (sign);
}

static long	ft_parse_number(const char *s, int i, int sign, int *error)
{
	long	res;

	res = 0;
	while (s[i])
	{
		if (s[i] < '0' || s[i] > '9')
		{
			*error = 1;
			return (0);
		}
		res = res * 10 + (s[i] - '0');
		if ((sign == 1 && res > 2147483647)
			|| (sign == -1 && res > 2147483648))
		{
			*error = 1;
			return (0);
		}
		i++;
	}
	return (res * sign);
}

long	ft_atoi(const char *s, int *error)
{
	int	sign;
	int	i;

	*error = 0;
	sign = ft_get_sign(s, &i);
	if (sign == 0)
	{
		*error = 1;
		return (0);
	}
	return (ft_parse_number(s, i, sign, error));
}
