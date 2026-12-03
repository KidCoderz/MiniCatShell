/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   itoa.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/26 13:37:52 by awarlamo          #+#    #+#             */
/*   Updated: 2025/06/07 17:01:50 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static int	siz(long int n)
{
	int	size;

	size = 0;
	if (n == 0)
		return (1);
	if (n < 0)
	{
		n = -n;
		size++;
	}
	while (n > 0)
	{
		size++;
		n = n / 10;
	}
	return (size);
}

char	*ft_itoa(int n)
{
	char		*nbr;
	int			size;
	int			i;
	long int	o;

	i = 0;
	o = n;
	size = siz((long int)n);
	nbr = malloc(size + 1);
	if (!nbr)
		return (0);
	nbr[size] = '\0';
	if (n < 0)
	{
		nbr[i] = '-';
		i++;
		o = o * (-1);
	}
	while (--size >= i)
	{
		nbr[size] = (o % 10) + '0';
		o = o / 10;
	}
	return (nbr);
}
