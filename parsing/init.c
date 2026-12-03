/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: awarlamo <awarlamo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/17 10:57:43 by cabarrou          #+#    #+#             */
/*   Updated: 2025/06/10 15:42:04 by awarlamo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	new_env_arg(t_data **data, char **tmp_key, char **tmp_value)
{
	t_env	*new;

	new = init_env(*tmp_key, *tmp_value);
	if (!new)
		return (MALLOC_ERROR);
	addback_env_know(&(*data)->env, new);
	restart(tmp_key);
	restart(tmp_value);
	return (0);
}

int	copy_env_lst(char **env, t_data **data)
{
	int		i;
	t_env	*new;
	char	*key;
	char	*value;

	i = 0;
	while (env[i])
	{
		key = get_key(env[i]);
		value = get_value(env[i]);
		new = init_env(key, value);
		if (!new)
			return (MALLOC_ERROR);
		addback_env_know(&(*data)->env, new);
		free(key);
		free(value);
		i++;
	}
	return (0);
}

int	init_data(char **env, t_data **data)
{
	(void)env;
	(*data)->last_code = 0;
	(*data)->env = NULL;
	copy_env_lst(env, data);
	if ((*data)->env == NULL && env[0])
		return (MALLOC_ERROR);
	(*data)->last_chunk = NULL;
	(*data)->error_code = 0;
	(*data)->chunks = NULL;
	return (0);
}
