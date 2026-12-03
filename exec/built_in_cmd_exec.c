/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   built_in_cmd_exec.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: awarlamo <awarlamo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/07 12:16:34 by awarlamo          #+#    #+#             */
/*   Updated: 2025/06/07 12:16:34 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	write_return(t_data *data, t_cmd *cmd)
{
	data->last_code = 127;
	ft_putstr(cmd->name, 2);
	ft_putstr(": command not found\n", 2);
	return (3);
}

int	built_parent(int pid_ini, t_chunks *chunk, t_data *data, t_exec_utils *util)
{
	int	i;

	i = -14242;
	if (pid_ini == 0)
		i = (built_in_exec(chunk, &data, util));
	else if (ft_strcmp(chunk->cmd->name, "export") == 0)
		i = (export(&data->env, chunk, data));
	else if (ft_strcmp(chunk->cmd->name, "unset") == 0)
		i = (unset(&data->env, chunk));
	else if (ft_strcmp(chunk->cmd->name, "cd") == 0)
		i = change_d(chunk->cmd, data->env, data);
	else if (data->chunks->cmd
		&& ft_strncmp("exit", data->chunks->cmd->name, 5) == 0)
	{
		if (exit_check_arg(chunk, data) == 0)
		{
			multiple_close(util);
			free(util);
			exit_all(chunk, data);
		}
	}
	if (i != -14242)
		data->last_code = i;
	return (0);
}

int	exec_cmd(t_data *data, t_chunks *chunk, t_exec_utils *utils)
{
	t_chunks	*new;
	char		**arg;
	char		**envp;
	char		*path;

	new = chunk;
	if (!new)
		return (ERROR);
	if (new->cmd->built_in == false)
	{
		envp = list_to_char(data->env);
		path = cherche_path(new->cmd->name, data->env, data);
		if (!path)
			return (-1);
		arg = get_arg(new);
		if (!arg)
			return_and_free(-1, path);
		free(utils);
		g_pid = 124;
		data->last_code = execve(path, arg, envp);
	}
	if (new->cmd->built_in == true)
		built_in_exec(new, &data, utils);
	exit(data->last_code);
}

int	exec_line(t_chunks *chunk, t_data *data, t_exec_utils *utils)
{
	signal(SIGQUIT, SIG_DFL);
	if (exec_cmd(data, chunk, utils) < 0)
		return (ERROR);
	return (0);
}

int	built_in_exec(t_chunks *lst, t_data **data, t_exec_utils *utils)
{
	int	i;

	free(utils);
	i = -4242;
	if (ft_strcmp(lst->cmd->name, "env") == 0)
		ft_print_env((*data)->env, 1);
	if (ft_strcmp(lst->cmd->name, "pwd") == 0)
		i = pwd(lst->cmd, *data);
	if (ft_strcmp(lst->cmd->name, "echo") == 0)
		ft_echo(lst);
	if (i != -4242)
		(*data)->last_code = i;
	exit((*data)->last_code);
}
