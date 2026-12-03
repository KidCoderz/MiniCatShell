/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cabarrou <cabarrou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/21 13:04:14 by cabarrou          #+#    #+#             */
/*   Updated: 2025/06/17 14:58:52 by cabarrou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*search_env(t_env *env, char *tmp)
{
	t_env	*first;

	first = env;
	if (!tmp || empty(tmp) == 1)
		return (free(tmp), NULL);
	while (first)
	{
		if (ft_strcmp(tmp, first->key) == 0)
		{
			free(tmp);
			if (first->value)
				return (cpy_malloc(first->value));
			return (NULL);
		}
		first = first->next;
	}
	free(tmp);
	return (NULL);
}

int	check_expand(char *av, int i, t_data **data, char **tmp)
{
	char	*res;

	res = ft_itoa((*data)->error_code);
	if (av[i] == ' ' || !av[i] || av[i] == '?')
	{
		if (!av[i] || av[i] == ' ')
			(*tmp) = join_char(*tmp, '$');
		else
			(*tmp) = ft_strjoin_free(*tmp, res, 1);
		free(res);
		return (1);
	}
	free(res);
	return (0);
}

void	parse_expand(char *res, char **tmp, t_data **data)
{
	int	i;

	i = 0;
	while (res[i])
	{
		if (res[i] != ' ')
			*tmp = join_char(*tmp, res[i]);
		else
			new_arg(data, tmp);
		i++;
	}
}

int	expand_vars(char *av, int i, t_data **data, char **tmp)
{
	char	*res;

	res = ft_calloc(sizeof(char), 1);
	i++;
	if (check_expand(av, i, data, tmp) == 1)
		return (free(res), i);
	while (check_char(av, i) == 0 && av[i] && av[i] != '\n')
	{
		if (stop_char(av, i) != 0)
			break ;
		res = join_char(res, av[i]);
		i++;
	}
	res = search_env((*data)->env, res);
	if (*tmp && res)
		parse_expand(res, tmp, data);
	free(res);
	return (i - 1);
}

int	quotes_expand(char *av, int i, t_data **data, char **tmp)
{
	char	*res;

	res = ft_calloc(sizeof(char), 1);
	i++;
	if (check_expand(av, i, data, tmp) == 1)
		return (free(res), i);
	while (check_char(av, i) == 0 && av[i])
	{
		if (stop_char(av, i))
			break ;
		res = join_char(res, av[i]);
		i++;
	}
	if (empty(res))
	{
		(*tmp) = join_char(*tmp, '$');
		free(res);
		return (i);
	}
	res = search_env((*data)->env, res);
	if (*tmp && res)
		(*tmp) = ft_strjoin_free(*tmp, res, 1);
	free(res);
	return (i - 1);
}
