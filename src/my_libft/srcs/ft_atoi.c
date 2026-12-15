/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dlanehar <dlanehar@student.42angouleme.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/16 09:38:52 by dlanehar          #+#    #+#             */
/*   Updated: 2026/12/15 11:04:52 by dlanehar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../headers/libft.h"

static	t_lib_errors	create_num(const char *str, int *i, int *nb, int s)
{
	int	limit;

	limit = INT_MIN;
	if (s > 0)
		limit = -INT_MAX;
	while (str[*i] >= '0' && str[*i] <= '9')
	{
		if (*nb < (limit + (str[*i] - '0')) / 10)
			return (LIB_OVERFLOW);
		*nb = *nb * 10 - (str[*i] - '0');
		(*i)++;
	}
	return (LIB_OK);
}

int	ft_atoi(const char *str, t_lib_errors *err)
{
	int	i;
	int	nb;
	int	s;

	i = 0;
	nb = 0;
	s = 1;
	*err = LIB_OK;
	while (str[i] == 32 || (str[i] >= 9 && str[i] <= 13))
		i++;
	if (str[i] == '+' || str[i] == '-')
	{
		if (str[i] == '-')
			s = s * -1;
		i++;
	}
	if (!(str[i] >= '0' && str[i] <= '9'))
		return (0);
	*err = create_num(str, &i, &nb, s);
	if (*err != LIB_OK)
		return (0);
	return (nb * -s);
}
