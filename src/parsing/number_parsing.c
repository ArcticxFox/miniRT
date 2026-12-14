/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   number_parsing.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ejones <ejones.42angouleme@gmail.com>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/19 15:35:08 by dlanehar          #+#    #+#             */
/*   Updated: 2026/12/14 17:19:08 by ejones           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

t_errors	parse_int_array(char **input, mlx_color *rgb, int lower, int upper)
{
	int		i;
	int		*colour[3];

	colour[0] = (int*)&rgb->r;
	colour[1] = (int*)&rgb->g;
	colour[2] = (int*)&rgb->b;
	i = 0;
	while (input[i])
	{
		if (i >= 3)
			return (MRT_PARSE_LINE_ERR);
		if (!valid_number(input[i]))
			return (MRT_INVALID_NUM);
		*colour[i] = ft_atoi(input[i]);
		printf("fuck me %d\n", *colour[i]);
		if (*colour[i] < lower || *colour[i] > upper)
			return (MRT_OUT_OF_BOUNDS);
		i++;
	}
	if (i != 3)
		return (1);
	return (MRT_OK);
}

t_errors	parse_float_array(char **in, t_vec *coords, double low, double up)
{
	int		i;
	double	*coordinate[3];

	coordinate[0] = &coords->x;
	coordinate[1] = &coords->y;
	coordinate[2] = &coords->z;
	i = 0;
	while (in[i])
	{
		if (i >= 3)
			return (MRT_PARSE_LINE_ERR);
		if (!valid_float_number(in[i]))
			return (MRT_INVALID_NUM);
		(*coordinate)[i] = ft_atof(in[i]);
		if ((*coordinate)[i] < low || (*coordinate)[i] > up)
			return (MRT_OUT_OF_BOUNDS);
		i++;
	}
	if (i != 3)
		return (MRT_PARSE_LINE_ERR);
	return (MRT_OK);
}

int	valid_number(char *str)
{
	int	i;

	if (!str)
		return (0);
	i = 0;
	if (str[0] == '+' || str[0] == '-')
		i++;
	if (!str[i])
		return (0);
	while (str[i])
	{
		if (!ft_isdigit(str[i]))
			return (0);
		i++;
	}
	return (1);
}

static int	loop_thru_str(char *str, int i)
{
	while (str[i] && str[i] != '.')
	{
		if (!ft_isdigit(str[i]))
			return (0);
		i++;
	}
	if (str[i] == '.')
	{
		i++;
		if (!str[i])
			return (0);
		while (str[i])
		{
			if (!ft_isdigit(str[i]))
				return (0);
			i++;
		}
	}
	return (1);
}

int	valid_float_number(char *str)
{
	int	i;
	int	ret;

	if (!str)
		return (0);
	i = 0;
	if (str[0] == '+' || str[0] == '-')
		i++;
	if (!str[i])
		return (0);
	ret = loop_thru_str(str, i);
	return (ret);
}
