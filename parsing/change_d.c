/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   change_d.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: awarlamo <awarlamo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/28 16:09:42 by marvin            #+#    #+#             */
/*   Updated: 2025/06/16 20:50:05 by awarlamo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	old_pwd(char *old, t_env *env)
{
	while (env)
	{
		if (ft_strcmp(env->key, "OLDPWD") == 0)
		{
			free(env->value);
			env->value = ft_strjoin(old, "\0");
		}
		env = env->next;
	}
}

void	newpwd(char *pw, t_data *data)
{
	t_env	*env;
	t_env	*cpy;
	char	*old;

	env = data->env;
	cpy = env;
	old = NULL;
	while (cpy)
	{
		if (ft_strcmp(cpy->key, "PWD") == 0)
		{
			old = ft_strjoin(cpy->value, "\0");
			free(cpy->value);
			cpy->value = ft_strjoin(pw, "\0");
		}
		cpy = cpy->next;
	}
	old_pwd(old, env);
	free(pw);
	free(old);
}

char	*get_value_env(char *str, t_env *env)
{
	t_env	*cpy;

	cpy = env;
	while (cpy)
	{
		if (ft_strcmp(cpy->key, str) == 0)
			return (cpy->value);
		cpy = cpy->next;
	}
	return (NULL);
}

int	cd_args(t_cmd *dir)
{
	if (dir->next && dir->next->next)
	{
		ft_putstr("too many arguments\n", 2);
		return (1);
	}
	return (0);
}

int	change_d(t_cmd *first, t_env *env, t_data *data)
{
	int		i;
	char	*directory;
	t_cmd	*dir;

	dir = first;
	if (cd_args(dir) == 1)
		return (1);
	if (dir->next == NULL)
		directory = ft_strjoin(get_value_env("HOME", env), "\0");
	else
		directory = dir->next->name;
	if (!directory)
	{
		ft_putstr("home is not set !! pls chill\n", 2);
		if (dir->next == NULL)
			free(directory);
		return (1);
	}
	i = chdir(directory);
	newpwd(get_pwd(data), data);
	if (i != 0)
		return (data->last_code = 1, write_error(directory, dir, data));
	if (dir->next == NULL)
		free(directory);
	return (0);
}
