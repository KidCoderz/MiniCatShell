/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mini_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cabarrou <cabarrou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/16 15:13:28 by cabarrou          #+#    #+#             */
/*   Updated: 2025/06/09 21:31:00 by cabarrou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*ft_strjoin_free(char *strs, char *sep, int p)
{
	char	*string;
	int		i;
	int		j;

	i = 0;
	j = 0;
	string = ft_calloc(sizeof(char), ft_strlen(strs) + ft_strlen(sep) + 1);
	if (!string)
		return (NULL);
	while (strs && strs[i])
	{
		string[i] = strs[i];
		i++;
	}
	while (sep && sep[j])
	{
		string[i] = sep[j];
		i++;
		j++;
	}
	if (p == 1)
		if (strs)
			free(strs);
	string[i] = '\0';
	return (string);
}

int	check_cmd(char *name)
{
	if (ft_strcmp(name, "exit") == 0)
		return (1);
	if (ft_strcmp(name, "cd") == 0)
		return (1);
	if (ft_strcmp(name, "echo") == 0)
		return (1);
	if (ft_strcmp(name, "pwd") == 0)
		return (1);
	if (ft_strcmp(name, "export") == 0)
		return (1);
	if (ft_strcmp(name, "env") == 0)
		return (1);
	if (ft_strcmp(name, "unset") == 0)
		return (1);
	return (0);
}

int	nb_col(char **txt)
{
	int	i;

	i = 0;
	while (txt[i])
		i++;
	return (i);
}

void	restart(char **s)
{
	free(*s);
	*s = ft_calloc(sizeof(char), 1);
}

char	*cpy_malloc(char *src)
{
	int		i;
	char	*dest;
	int		size;

	i = 0;
	size = 0;
	while (src[size])
		size++;
	dest = ft_calloc(sizeof(char), size + 1);
	if (!dest)
		return (NULL);
	while (src[i] != '\0')
	{
		dest[i] = src[i];
		i++;
	}
	dest[i] = '\0';
	return (dest);
}
