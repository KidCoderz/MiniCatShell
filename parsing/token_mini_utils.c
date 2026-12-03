/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_mini_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cabarrou <cabarrou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/21 13:10:39 by cabarrou          #+#    #+#             */
/*   Updated: 2025/06/17 11:52:16 by cabarrou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	check_char(char *l, int i)
{
	if (l[i] == '<')
		return (1);
	if (l[i] == '>')
		return (1);
	if (l[i] == ' ')
		return (1);
	if (l[i] == '\t')
		return (1);
	if (l[i] == '|')
		return (1);
	if (l[i] == '$')
		return (1);
	return (0);
}

int	empty(char *str)
{
	int	i;

	i = 0;
	while (str[i])
		i++;
	if (i < 1)
		return (1);
	return (0);
}

int	all_spaces(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] != ' ' && str[i] != '\t')
			return (1);
		i++;
	}
	return (0);
}

int	stop_char(char *av, int i)
{
	if (av[i] == 34)
		return (1);
	if (av[i] == 39)
		return (1);
	if (av[i] == '=')
		return (1);
	if (av[i] == ']')
		return (1);
	if (av[i] == '\\')
		return (1);
	if (av[i] == '%')
		return (1);
	if (av[i] == ':')
		return (1);
	if (av[i] == '.')
		return (1);
	if (av[i] == '/')
	{
		return (1);
	}
	return (0);
}
