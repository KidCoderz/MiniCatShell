/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: awarlamo <awarlamo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/07 12:01:35 by awarlamo          #+#    #+#             */
/*   Updated: 2025/06/07 12:01:35 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	lst_size_chunk(t_chunks *first)
{
	int			i;
	t_chunks	*list;

	list = first;
	i = 0;
	while (list)
	{
		i++;
		list = list->next;
	}
	return (i);
}

int	return_and_free(int return_nb, char *need_to_free)
{
	free(need_to_free);
	return (return_nb);
}

char	**get_arg(t_chunks *minilist)
{
	t_chunks	*new;
	char		**arg;
	int			i;

	i = 0;
	new = minilist;
	arg = malloc(sizeof(char *) * (lst_size_cmd(new->cmd) + 1));
	if (!arg)
		return (NULL);
	arg[0] = ft_strjoin(new->cmd->name, "\0");
	while (new->cmd)
	{
		arg[i] = ft_strjoin(new->cmd->name, "\0");
		new->cmd = new->cmd->next;
		i++;
	}
	arg[i] = NULL;
	return (arg);
}

char	**list_to_char(t_env *env)
{
	char	**env_ret;
	int		i;

	i = 0;
	env_ret = ft_calloc(sizeof(char *), lst_size_env(env) + 1);
	if (!env_ret)
		return (NULL);
	while (env)
	{
		if (env->value == NULL)
			env_ret[i] = ft_strjoin(env->key, "\0");
		else
			env_ret[i] = ft_strjoin(env->key, "=");
		if (env->key != NULL)
			env_ret[i] = ft_strjoin_free(env_ret[i], env->value, 1);
		i++;
		env = env->next;
	}
	env_ret[i] = NULL;
	return (env_ret);
}

int	ft_atoi(const char *str)
{
	int	len;
	int	sig;
	int	nb;

	sig = 0;
	len = 0;
	nb = 0;
	while ((str[len] >= 9 && str[len] <= 13) || (str[len] == 32))
	{
		len++;
	}
	if (str[len] == '-' || str[len] == '+')
	{
		if (str[len] == '-')
			sig++;
		len++;
	}
	while ((str[len] >= '0') && (str[len] <= '9'))
	{
		nb = (nb * 10) + (str[len] - 48);
		len++;
	}
	if (sig % 2 == 0)
		return (nb);
	return (-nb);
}
