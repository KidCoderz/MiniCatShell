/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/15 13:15:30 by awarlamo          #+#    #+#             */
/*   Updated: 2025/06/07 17:01:22 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	*ft_calloc(size_t n, size_t size)
{
	void	*res;
	char	*resbis;
	size_t	i;

	i = 0;
	if (size * n > 2147483647)
		return (0);
	res = malloc(n * size);
	if (!res)
		return (NULL);
	if (n == 0 || size == 0)
		return (res);
	resbis = (char *)res;
	while (i < n * size)
	{
		resbis[i] = '\0';
		i++;
	}
	return (res);
}
