/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atof.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dlanehar <dlanehar@student.42angouleme.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/11 08:55:32 by dlanehar          #+#    #+#             */
/*   Updated: 2026/12/15 02:33:28 by dlanehar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../headers/libft.h"

static	t_lib_errors	create_whole(const char *str, int *i, double *nb)
{
	int	digit;

	while (str[*i] >= '0' && str[*i] <= '9')
	{
		digit = str[*i] - '0';
		if (*nb > (DBL_MAX - digit) / 10.0)
			return (LIB_OVERFLOW);
		*nb = *nb * 10.0 + digit;
		(*i)++;
	}
	return (LIB_OK);
}

static	t_lib_errors	create_fraction(const char *str, int *i, double *nb)
{
	double	fraction;
	double	digit;

	fraction = 0.1;
	if (str[*i] == '.')
	{
		(*i)++;
		while (str[*i] >= '0' && str[*i] <= '9')
		{
			digit = fraction * (str[*i] - '0');
			if (*nb > DBL_MAX - digit)
				return (LIB_OVERFLOW);
			*nb += digit;
			fraction /= 10.0;
			(*i)++;
		}
	}
	return (LIB_OK);
}

static double	create_num(const char *str, t_lib_errors *err)
{
	int		i;
	double	nb;

	i = 0;
	nb = 0;
	*err = create_whole(str, &i, &nb);
	if (*err != LIB_OK)
		return (0);
	*err = create_fraction(str, &i, &nb);
	if (*err != LIB_OK)
		return (0);
	return (nb);
}

double	ft_atof(const char *str, t_lib_errors *err)
{
	int		i;
	double	sign;
	double	nb;

	i = 0;
	sign = 1;
	nb = 0;
	*err = LIB_OK;
	while (str[i] == 32 || (str[i] >= 9 && str[i] <= 13))
		i++;
	if (str[i] == '+' || str[i] == '-')
	{
		if (str[i] == '-')
			sign = -1;
		i++;
	}
	nb = create_num(&str[i], err);
	if (*err != LIB_OK)
		return (0);
	return (nb * sign);
}
