/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: masbane <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/05 12:59:23 by masbane           #+#    #+#             */
/*   Updated: 2026/01/05 12:59:40 by masbane          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	word_count(const char *s)
{
	int	count;
	int	in_word;

	count = 0;
	in_word = 0;
	while (*s)
	{
		if (*s != ' ' && *s != '\t' && !in_word)
		{
			in_word = 1;
			count++;
		}
		else if (*s == ' ' || *s == '\t')
			in_word = 0;
		s++;
	}
	return (count);
}

static char	*word_dup(const char *s, int start, int end)
{
	char	*word;
	int		i;

	word = malloc(sizeof(char) * (end - start + 1));
	if (!word)
		return (NULL);
	i = 0;
	while (start < end)
		word[i++] = s[start++];
	word[i] = '\0';
	return (word);
}

static int	fill_one_word(const char *s, char **res, int j, int *i)
{
	int	k;

	while (s[*i] == ' ' || s[*i] == '\t')
		(*i)++;
	if (!s[*i])
		return (0);
	k = *i;
	while (s[*i] && s[*i] != ' ' && s[*i] != '\t')
		(*i)++;
	res[j] = word_dup(s, k, *i);
	if (!res[j])
		return (0);
	return (1);
}

static int	fill_split(const char *s, char **res)
{
	int	i;
	int	j;
	int	wc;

	i = 0;
	j = 0;
	wc = word_count(s);
	while (s[i] && j < wc)
	{
		if (!fill_one_word(s, res, j, &i))
		{
			while (--j >= 0)
				free(res[j]);
			return (0);
		}
		j++;
	}
	res[j] = NULL;
	return (1);
}

char	**ft_split_spaces(const char *s)
{
	char	**res;
	int		wc;

	if (!s)
		return (NULL);
	wc = word_count(s);
	res = malloc(sizeof(char *) * (wc + 1));
	if (!res)
		return (NULL);
	if (!fill_split(s, res))
	{
		free(res);
		return (NULL);
	}
	return (res);
}
