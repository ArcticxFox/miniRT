/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_line_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dlanehar <dlanehar@student.42angouleme.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/11 11:21:29 by dlanehar          #+#    #+#             */
/*   Updated: 2026/12/16 00:48:56 by dlanehar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

t_errors	parse_coords(char *str, t_vec *coords, double lower, double upper)
{
	char		**input;
	int			i;
	t_errors	ret;

	ret = MRT_OK;
	input = split_multi_comma(str, &ret);
	if (!input)
	{
		if (ret == MRT_OK)
			ret = MRT_PARSE_LINE_ERR;
		return (ret);
	}
	i = 0;
	while (input[i])
		i++;
	if (i > 3)
	{
		ft_free_array(input);
		return (MRT_PARSE_LINE_ERR);
	}
	ret = parse_float_array(input, coords, lower, upper);
	ft_free_array(input);
	return (ret);
}

t_errors	parse_nov(char *str, t_vec *NOV)
{
	t_errors	ret;

	ret = parse_coords(str, NOV, -1.0, 1.0);
	if (ret != MRT_OK)
	{
		if (ret == MRT_OUT_OF_BOUNDS)
			return (MRT_BAD_NOV);
		return (ret);
	}
	if (NOV->x == 0 && NOV->y == 0 && NOV->z == 0)
		return (MRT_NULL_VECTOR);
	if (!is_normalised(*NOV))
		return (MRT_NON_NORMALISED);
	return (ret);
}

char	**split_multi_comma(char *str, t_errors *err)
{
	int		i;
	int		len;
	char	**res;

	if (!str)
		return (NULL);
	len = ft_strlen(str);
	i = 0;
	if (str[0] == ',' || str[len - 1] == ',')
		return (NULL);
	while (str[i])
	{
		if (str[i] == ',' && str[i + 1] == ',')
			return (NULL);
		i++;
	}
	res = ft_split(str, ',');
	if (!res)
	{
		*err = MRT_MALLOC;
		return (NULL);
	}
	return (res);
}

t_errors	parse_colours(char *str, mlx_color *rgb)
{
	char		**colours;
	t_errors	ret;

	ret = MRT_OK;
	colours = split_multi_comma(str, &ret);
	if (!colours)
	{
		if (ret == MRT_OK)
			ret = MRT_PARSE_LINE_ERR;
		return (ret);
	}
	ret = parse_int_array(colours, rgb, 0, 255);
	rgb->a = 255;
	ft_free_array(colours);
	return (ret);
}

t_errors	do_colour_parsing(char *str, mlx_color *rgb)
{
	t_errors	ret;

	ret = MRT_OK;
	ret = parse_colours(str, rgb);
	if (ret != MRT_OK)
	{
		if (ret == MRT_OUT_OF_BOUNDS)
			return (MRT_BAD_COLOUR);
		return (ret);
	}
	return (ret);
}
