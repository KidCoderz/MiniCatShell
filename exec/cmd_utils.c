/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: awarlamo <awarlamo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/07 12:09:14 by awarlamo          #+#    #+#             */
/*   Updated: 2025/06/07 12:09:14 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*ft_env(char **envp)
{
	int		i;
	int		j;
	char	*copie;

	i = 0;
	if (!envp || !envp[0])
		return (NULL);
	while (ft_strncmp("PATH=", envp[i], 5) != 0)
		i++;
	copie = envp[i];
	if (!envp[i])
		return (NULL);
	j = 5;
	return (&copie[j]);
}

char	**get_path_directories(char **envp)
{
	char	*path;
	char	**directories;

	path = ft_strjoin(ft_env(envp), "\0");
	if (!path)
		return (NULL);
	directories = ft_split(path, ':');
	free(path);
	return (directories);
}

char	*find_executable(char *cmd, char **directories, t_data *data)
{
	int		i;
	char	*full_path;

	i = 0;
	while (directories[i])
	{
		full_path = ft_strjoin(directories[i], "/");
		full_path = ft_strjoin_free(full_path, cmd, 1);
		if (access(full_path, F_OK) == 0)
		{
			data->last_code = 126;
			return (full_path);
		}
		free(full_path);
		i++;
	}
	return (NULL);
}

int	get_cmd_f(char *cmd, char **envp, t_data *data)
{
	char	**directories;
	char	*executable;

	directories = get_path_directories(envp);
	if (!directories)
		return (0);
	executable = find_executable(cmd, directories, data);
	free_split(directories);
	free(executable);
	return (1);
}

char	*cherche_path(char *cmd, t_env *env, t_data *data)
{
	char	**directories;
	char	*executable;
	char	**envp;

	envp = list_to_char(env);
	if (access(cmd, X_OK) == 0)
		return (ft_strjoin(cmd, "\0"));
	if (get_cmd_f(cmd, envp, data) == 0)
		return (NULL);
	else if (get_cmd_f(cmd, envp, data) == 2)
		return (NULL);
	directories = get_path_directories(envp);
	if (!directories)
		return (NULL);
	executable = find_executable(cmd, directories, data);
	free_split(envp);
	free_split(directories);
	ft_strjoin(executable, cmd);
	return (executable);
}
