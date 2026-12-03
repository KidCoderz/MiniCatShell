/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: awarlamo <awarlamo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/15 16:53:51 by awarlamo          #+#    #+#             */
/*   Updated: 2025/06/16 17:07:08 by awarlamo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// va return un char * contenant le pwd /!\ ne pas oublier de free

#include "../minishell.h"
#include <errno.h>

char	*get_malloc_pwd(int j, int i)
{
	char	*pp;

	pp = NULL;
	if (j == ERANGE)
	{
		pp = malloc(i);
		if (!pp)
			return (NULL);
		while (getcwd(pp, i) == NULL && errno == ERANGE)
		{
			free(pp);
			i++;
			pp = malloc(sizeof(char) * i + 1);
			if (!pp)
				return (NULL);
		}
		if (getcwd(pp, i) == NULL)
		{
			free(pp);
			ft_putstr("error file\n", 2);
			return (NULL);
		}
	}
	return (pp);
}

char	*get_pwd(t_data *data)
{
	char	*pwd;
	int		i;
	int		j;

	i = 21;
	(void)data;
	pwd = malloc(sizeof(char) * 2);
	if (getcwd(pwd, 2) == NULL)
	{
		free(pwd);
		j = errno;
		pwd = get_malloc_pwd(j, i);
		if (pwd == NULL)
		{
			ft_putstr("error retrieving current dir\n", 2);
			return (NULL);
		}
		return (pwd);
	}
	return (pwd);
}

int	pwd(t_cmd *cmd, t_data *data)
{
	char	*pwd;

	if (cmd->next)
	{
		if (cmd->next->name[0] == '-')
		{
			ft_putstr("invalid option : ", 2);
			ft_putstr(cmd->next->name, 2);
			ft_putstr("\n", 2);
			return (1);
		}
	}
	pwd = get_pwd(data);
	if (pwd != NULL)
	{
		ft_putstr(pwd, 1);
		ft_putstr("\n", 1);
		free(pwd);
		return (0);
	}
	free(pwd);
	return (1);
}
