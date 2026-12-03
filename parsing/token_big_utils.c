/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_big_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cabarrou <cabarrou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/04 20:27:50 by cabarrou          #+#    #+#             */
/*   Updated: 2025/06/10 14:57:57 by cabarrou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	fill_name(char *av, int i, t_data **data, t_in_outputs **puts)
{
	while (av[i] == ' ' || av[i] == '\t')
		i++;
	(*puts)->name = ft_calloc(sizeof(char), 1);
	while (av[i] && (check_char(av, i) == 0 || av[i] == '$'))
	{
		if (av[i] == 34 || av[i] == 39)
		{
			(*puts)->quotes = 1;
			i = guillemets_tmp(av, i, &(*puts)->name, data);
		}
		else if (av[i] == '$' && (*puts)->mode != 2)
			i = (expand_vars(av, i, data, &(*puts)->name));
		else
			(*puts)->name = join_char((*puts)->name, av[i]);
		i++;
	}
	if (!(*puts)->name)
		return (MALLOC_ERROR);
	return (i - 1);
}

char	*copy_name(char *av, int i, char *res, int start)
{
	int		j;
	char	g;

	j = 0;
	while (start < i)
	{
		if (av[start] == 34 || av[start] == 39)
		{
			g = av[start++];
			while (av[start] != g)
				res[j++] = av[start++];
			start++;
		}
		else
			res[j++] = av[start++];
	}
	res[j] = '\0';
	return (res);
}

char	*join_char(char *s1, char l)
{
	char	*string;
	int		i;

	i = 0;
	string = ft_calloc(sizeof(char), ft_strlen(s1) + 2);
	if (!string)
		return (NULL);
	while (s1[i])
	{
		string[i] = s1[i];
		i++;
	}
	string[i] = l;
	i++;
	string[i] = '\0';
	free(s1);
	return (string);
}

int	guillemets(char *av, int i)
{
	char	l;

	l = av[i];
	i++;
	while (av[i] != l && av[i])
		i++;
	return (i);
}
