/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_sec.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: awarlamo <awarlamo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/07 12:22:21 by awarlamo          #+#    #+#             */
/*   Updated: 2025/06/07 12:22:21 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	ft_isalpha(char *c)
{
	int	i;

	i = 0;
	while (c[i])
	{
		if (c[i] >= 'a' && c[i] <= 'z')
			return (1);
		if (c[i] >= 'A' && c[i] <= 'Z')
			return (1);
		i++;
	}
	return (0);
}

int	check_all(char *cmd, char *cp, char *path, t_data *data)
{
	struct stat	sb;

	if (stat(cmd, &sb) == 0 && ft_isalpha(cmd) == 0)
	{
		ft_putstr(cmd, 2);
		ft_putstr(" : is a directory or a file\n", 2);
		data->last_code = 126;
		return (true);
	}
	cp = ft_strjoin("/usr", cmd);
	if (access(cp, X_OK) == 0 || (path && access(path, X_OK) == 0))
	{
		free(cp);
		data->last_code = 127;
		return (2);
	}
	free(cp);
	if (access(cmd, X_OK) == 0)
		return (0);
	data->last_code = 127;
	return (ft_putstr("no such file or directory\n", 2), 1);
}

int	is_file(char *cmd, t_data *data)
{
	char	*cp;
	char	*path;
	int		ret;

	path = get_pwd(NULL);
	cp = NULL;
	path = ft_strjoin_free(path, "/", 1);
	path = ft_strjoin_free(path, cmd, 1);
	if (ft_strncmp(cmd, "/", 1) == 0 || ft_strncmp(cmd, ".", 1) == 0)
	{
		if (cmd[0] && cmd[1] && cmd[2]
			&& access(cmd + 2, F_OK) == 0 && access(cmd + 2, X_OK) != 0)
		{
			data->last_code = 126;
			ft_putstr(cmd + 2, 2);
			return (free(path), ft_putstr(" : permission denied\n", 2), 1);
		}
		ret = check_all(cmd, path, cp, data);
		if (ret != 0)
			return (free(cp), free(path), ret);
	}
	if (access(cmd, X_OK) == 0 || access(path, X_OK) == 0)
		return (free(path), 2);
	free(path);
	return (false);
}

int	is_char(char *c)
{
	int	i;

	i = 0;
	if (c[i] == '-' || c[i] == '+')
		i++;
	while (c[i])
	{
		if (!(c[i] >= '0' && c[i] <= '9'))
			return (1);
		i++;
	}
	return (0);
}

int	signe(t_chunks *chunk)
{
	if (chunk->input || chunk->output)
	{
		return (0);
	}
	return (1);
}
