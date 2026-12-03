/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenization.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cabarrou <cabarrou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/21 13:08:09 by cabarrou          #+#    #+#             */
/*   Updated: 2025/06/10 08:17:17 by cabarrou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	guillemets_tmp(char *av, int i, char **tmp, t_data **data)
{
	char	l;

	l = av[i];
	i++;
	while (av[i] != l && av[i])
	{
		if (av[i] == '$' && l == 34)
			i = quotes_expand(av, i, data, tmp);
		else
			*tmp = join_char(*tmp, av[i]);
		if (*tmp == NULL)
			return (MALLOC_ERROR);
		i++;
	}
	if (empty(*tmp) && (av[i + 1] == ' ' || !av[i + 1]))
		if (init_cmd((*data)->last_chunk, *tmp) == MALLOC_ERROR)
			return (MALLOC_ERROR);
	return (i);
}

int	new_arg(t_data **data, char **tmp)
{
	if (!tmp || empty(*tmp) == 1)
		return (1);
	if (init_cmd((*data)->last_chunk, *tmp) == MALLOC_ERROR)
		return (MALLOC_ERROR);
	restart(tmp);
	return (0);
}

int	new_in_out(char *av, int i, t_data *data)
{
	t_in_outputs	*new;
	char			l;

	l = av[i];
	new = init_puts();
	if (!new)
		return (MALLOC_ERROR);
	i++;
	if (av[i] == l)
	{
		new->mode = 2;
		i++;
	}
	else
		new->mode = 1;
	i = fill_name(av, i, &data, &new);
	if (l == '<')
		add_new(data->last_chunk, 1, new);
	else
		add_new(data->last_chunk, 2, new);
	if (i == MALLOC_ERROR)
		return (MALLOC_ERROR);
	return (i);
}

int	tokens(char *av, t_data **data, int i, char **tmp)
{
	if (av[i] == ' ' || av[i] == '\t')
	{
		if (new_arg(data, tmp) == MALLOC_ERROR)
			return (MALLOC_ERROR);
	}
	else if (av[i] == '<' || av[i] == '>')
	{
		if (new_arg(data, tmp) == MALLOC_ERROR)
			return (MALLOC_ERROR);
		i = new_in_out(av, i, *data);
	}
	else if (av[i] == 34 || av[i] == 39)
		i = guillemets_tmp(av, i, tmp, data);
	else if (av[i] == '$')
		i = expand_vars(av, i, data, tmp);
	else if (av[i] == '|')
	{
		if (new_arg(data, tmp) == MALLOC_ERROR)
			return (MALLOC_ERROR);
		if (init_chunk(*data) == MALLOC_ERROR)
			return (MALLOC_ERROR);
	}
	else
		*tmp = join_char(*tmp, av[i]);
	return (i);
}

int	tokenization(char *av, t_data **data)
{
	int		i;
	char	*tmp;

	i = 0;
	tmp = ft_calloc(sizeof(char), 1);
	if (!tmp)
		return (MALLOC_ERROR);
	while (av[i] == ' ')
		i++;
	while (av[i] && av[i] != '\n')
	{
		i = tokens(av, data, i, &tmp);
		if (i == MALLOC_ERROR || tmp == NULL)
			return (MALLOC_ERROR);
		i++;
	}
	new_arg(data, &tmp);
	free(tmp);
	return (0);
}
