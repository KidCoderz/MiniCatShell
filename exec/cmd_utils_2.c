/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_utils_2.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cabarrou <cabarrou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/16 21:08:18 by awarlamo          #+#    #+#             */
/*   Updated: 2025/06/17 18:47:15 by cabarrou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	exec_init(t_data *data)
{
	t_exec_utils	*utils;
	t_chunks		*new;
	int				nb;
	int				loop;

	nb = 0;
	new = data->chunks;
	utils = ft_calloc(sizeof(t_exec_utils), 1);
	if (!utils)
		return (MALLOC_ERROR);
	while (new)
	{
		if (check_no_path(data, 0, new, utils) != 0)
			return (free(utils), 0);
		loop = exec_loop(data, new, utils);
		if (loop == -51)
			new = new->next;
		else if (loop != 0)
			multiple_close(utils);
		new = new->next;
		nb++;
	}
	multiple_close(utils);
	free(utils);
	return (wait_sys(nb, data));
}

int	error_cmd(t_cmd *cmd, t_data *data)
{
	if (ft_strncmp(cmd->name, "./", 2) == 0)
	{
		data->last_code = 126;
		ft_putstr(cmd->name, 2);
		return (ft_putstr(": permission denied\n", 2), 1);
	}
	data->last_code = 127;
	ft_putstr(cmd->name, 2);
	return (ft_putstr(": command not found\n", 2), 1);
}

int	return_free_double(char **envp, char **dir, t_data *data, char *cmd)
{
	free_split(envp);
	free_split(dir);
	data->last_code = 126;
	free(cmd);
	return (0);
}

int	cmd_exist(t_cmd *com, t_data *data)
{
	char	*cmd;
	char	**dir;
	char	**envp;
	int		i;

	i = 0;
	envp = list_to_char(data->env);
	dir = get_path_directories(envp);
	while (dir[i])
	{
		cmd = ft_strjoin(dir[i], "/");
		cmd = ft_strjoin_free(cmd, com->name, 1);
		if (access(cmd, X_OK) == 0)
		{
			free_multiple_split(dir, envp, cmd);
			return (0);
		}
		if (access(cmd, F_OK) == 0 || access(com->name, F_OK) == 0)
			return (return_free_double(envp, dir, data, cmd));
		i++;
		free(cmd);
	}
	free_split(dir);
	free_split(envp);
	return (-1);
}
