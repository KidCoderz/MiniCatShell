/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_lists.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: awarlamo <awarlamo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 16:11:36 by cabarrou          #+#    #+#             */
/*   Updated: 2025/06/16 14:53:54 by awarlamo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	init_chunk(t_data *data)
{
	t_chunks	*new;

	new = ft_calloc(sizeof(t_chunks), 1);
	if (!new)
		return (MALLOC_ERROR);
	new->next = NULL;
	new->output = NULL;
	new->input = NULL;
	new->cmd = NULL;
	new->priority = 0;
	addback_chunk(&data->chunks, new);
	data->last_chunk = new;
	return (0);
}

int	init_cmd(t_chunks *chunk, char *content)
{
	t_cmd	*new;

	new = ft_calloc(sizeof(t_cmd), 1);
	if (!new)
		return (MALLOC_ERROR);
	new->next = NULL;
	new->name = cpy_malloc(content);
	if (!new->name)
		return (MALLOC_ERROR);
	if (check_cmd(content) == 1)
		new->built_in = true;
	else
		new->built_in = false;
	addback_cmd(&chunk->cmd, new);
	return (0);
}

t_in_outputs	*init_puts(void)
{
	t_in_outputs	*new;

	new = ft_calloc(sizeof(t_in_outputs), 1);
	if (!new)
		return (NULL);
	new->next = NULL;
	new->name = NULL;
	new->mode = 0;
	new->quotes = 0;
	return (new);
}

int	add_new(t_chunks *chunk, int in_or_out, t_in_outputs *new)
{
	if (in_or_out == 1)
	{
		if (chunk->priority == 0)
			chunk->priority = 1;
		addback_puts(&chunk->input, new);
	}
	else
	{
		if (chunk->priority == 0)
			chunk->priority = 2;
		addback_puts(&chunk->output, new);
	}
	return (0);
}

t_env	*init_env(char *key, char *value)
{
	t_env	*new;

	new = ft_calloc(sizeof(t_env), 1);
	if (!key)
		return (NULL);
	if (!new)
		return (NULL);
	new->next = NULL;
	new->key = cpy_malloc(key);
	if (!value)
		new->value = NULL;
	else
		new->value = cpy_malloc(value);
	return (new);
}
