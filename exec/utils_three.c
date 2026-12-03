/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_three.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: awarlamo <marvin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/09 03:20:46 by marvin            #+#    #+#             */
/*   Updated: 2025/06/09 03:20:46 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	minicat(t_data *data, t_chunks *chunk, t_exec_utils *utils)
{
	t_cmd			*cmd;

	cmd = chunk->cmd;
	if (!cmd || !cmd->name)
		return (2);
	if (is_file(cmd->name, data) == true)
		return (1);
	if (is_file(cmd->name, data) == 2)
		return (0);
	if ((cmd_exist(cmd, data) != 0 && check_cmd(cmd->name) != 1))
	{
		if (chunk->input && chunk->input->mode == 2)
			finish_heredoc(utils, chunk, data);
		if (access(cmd->name, F_OK) != 0)
			return (write_return(data, cmd));
	}
	if (empty(cmd->name) || (access(cmd->name, F_OK) == 0
			&& access(cmd->name, X_OK) != 0 && check_cmd(cmd->name) != 1))
		return (error_cmd(cmd, data));
	return (0);
}

int	exec_built(t_data *data, t_chunks *chunk, int i)
{
	if (((ft_strcmp(chunk->cmd->name, "echo") != 0)
			&& ft_strcmp(chunk->cmd->name, "env") != 0)
		&& ft_strcmp(chunk->cmd->name, "echo") != 0)
		return (1);
	i = fork();
	if (i == 0)
	{
		if (ft_strcmp(chunk->cmd->name, "env") == 0)
			ft_print_env((data->env), 1);
		if (ft_strcmp(chunk->cmd->name, "pwd") == 0)
			pwd(chunk->cmd, data);
		if (ft_strcmp(chunk->cmd->name, "echo") == 0)
			ft_echo(chunk);
		exit(data->last_code);
	}
	return (0);
}

void	exec_no_path(t_data *data, t_chunks *chunk, t_exec_utils *utils)
{
	int	i;

	i = 0;
	if (exec_built(data, chunk, i) != 0)
		built_parent(1, chunk, data, utils);
	wait_sys(1, data);
}

int	check_no_path(t_data *data, int pid, t_chunks *chunk, t_exec_utils *utils)
{
	t_env	*env;

	(void)pid;
	env = data->env;
	while (env)
	{
		if (ft_strcmp("PATH", env->key) == 0)
		{
			if (env->value)
				return (0);
			env->value = NULL;
		}
		env = env->next;
	}
	if (data->chunks && data->chunks->cmd
		&& data->chunks->cmd->built_in == true)
		exec_no_path(data, chunk, utils);
	else
	{
		data->last_code = 127;
		ft_putstr("Command not found\n", 2);
	}
	return (-1);
}

void	free_multiple_split(char **dir, char **envp, char *cmd)
{
	free_split(dir);
	free_split(envp);
	free(cmd);
}
