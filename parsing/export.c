/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: awarlamo <awarlamo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/04 20:33:13 by cabarrou          #+#    #+#             */
/*   Updated: 2025/06/16 19:53:18 by awarlamo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	correct_export(char *name)
{
	int	i;

	i = 0;
	if (name[i] == '=' && !name[i + 1])
		return (1);
	while (name[i] && name[i] != '=')
	{
		if ((name[i] < 65 || (name[i] > 90 && name[i] < 97) || name[i] > 122))
			if (name[i] != '_')
				return (1);
		i++;
	}
	if (check_arg_no_equal(name) == false)
		return (2);
	return (0);
}

bool	replace_export(t_env **env, t_env *arg)
{
	t_env	*cpy_env;

	cpy_env = *env;
	while (cpy_env)
	{
		if (ft_strcmp(cpy_env->key, arg->key) == 0)
		{
			free(cpy_env->value);
			cpy_env->value = ft_strjoin(arg->value, "\0");
			return (true);
		}
		cpy_env = cpy_env->next;
	}
	return (false);
}

int	export_add(char *key, char *value, t_env **env, t_cmd *new)
{
	t_env	*arg;

	arg = init_env(key, value);
	if (!arg)
		return (1);
	if (replace_export(env, arg) == false)
		addback_env(env, new);
	free_env(&arg);
	return (0);
}

int	export_multiple(t_env **env, t_cmd *new)
{
	int		i;
	char	*key;
	char	*value;

	i = 0;
	new = new->next;
	while (new)
	{
		key = get_key(new->name);
		value = get_value(new->name);
		if (correct_export(new->name) == 1)
		{
			ft_putstr(new->name, 2);
			ft_putstr(" is not a valid identifier\n", 2);
			i = 1;
		}
		else if (correct_export(new->name) == 0)
			if (export_add(key, value, env, new) == -1)
				return (-1);
		free (key);
		free(value);
		new = new->next;
	}
	return (i);
}

int	export(t_env **env, t_chunks *minilst, t_data *data)
{
	t_cmd	*new;
	int		i;

	new = minilst->cmd;
	i = 0;
	i = export_multiple(env, new);
	if (i != 0)
		data->last_code = 1;
	if (!(*env))
		return (ERROR);
	return (i);
}
