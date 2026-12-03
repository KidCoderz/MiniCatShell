/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_value_key.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: awarlamo <awarlamo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 14:57:11 by awarlamo          #+#    #+#             */
/*   Updated: 2025/06/16 14:46:11 by awarlamo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*get_value(char *str)
{
	int		i;
	int		j;
	char	*value;

	i = 0;
	j = 0;
	if (str == NULL)
		return (NULL);
	while (str[i] != 61 && str[i])
		i++;
	value = ft_calloc(sizeof(char), ft_strlen(str + i) + 1);
	if (!value)
		return (NULL);
	if (!str || str[i] == '\0' || !str[i + 1])
		return (free(value), NULL);
	i++;
	while (str && str[i])
	{
		value[j] = str[i];
		j++;
		i++;
	}
	value[j] = '\0';
	return (value);
}

char	*get_key(char *str)
{
	int		i;
	int		j;
	char	*key;

	i = 0;
	j = 0;
	key = ft_calloc(sizeof(char), ft_strlen(str) + 2);
	if (!key)
		return (NULL);
	while (str[i] && str[i] != '=')
	{
		key[j] = str[i];
		j++;
		i++;
	}
	key[j] = '\0';
	return (key);
}

//