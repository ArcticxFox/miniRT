/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cyl_parse.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dlanehar <dlanehar@student.42angouleme.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/19 13:02:42 by dlanehar          #+#    #+#             */
/*   Updated: 2026/12/15 02:17:53 by dlanehar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

t_errors	parse_positive_float(char *input, double *value)
{
	t_lib_errors	lib_err;

	lib_err = LIB_OK;
	if (!valid_float_number(input))
		return (MRT_INVALID_NUM);
	*value = ft_atof(input, &lib_err);
	if (lib_err != LIB_OK)
		return (MRT_OUT_OF_BOUNDS);
	if (*value <= 0)
		return (MRT_NEGATIVE_VALUE);
	return (MRT_OK);
}

t_errors	parse_cyl_data(char **split, t_cy *cyl)
{
	int			i;
	t_errors	ret;

	i = 0;
	ret = parse_coords(split[i], &cyl->center, -DBL_MAX, DBL_MAX);
	if (ret != MRT_OK)
		return (ret);
	i++;
	ret = parse_nov(split[i], &cyl->axis_dir);
	if (ret != MRT_OK)
		return (ret);
	i++;
	ret = parse_positive_float(split[i], &cyl->d);
	if (ret != MRT_OK)
		return (ret);
	i++;
	ret = parse_positive_float(split[i], &cyl->h);
	if (ret != MRT_OK)
		return (ret);
	i++;
	ret = do_colour_parsing(split[i], &cyl->rgb, i);
	if (ret != MRT_OK)
		return (ret);
	if (split[i + 1] != NULL)
		return (MRT_PARSE_LINE_ERR);
	return (MRT_OK);
}

t_errors	cylinder_parse(char **split, t_tmp_data *minirt)
{
	t_errors	ret;
	t_cy		*current_cyl;

	if (minirt->cyl_count == minirt->cyl_cap)
	{
		if (4 > INT_MAX - minirt->cyl_count)
			return (MRT_TOO_MANY_OBJS);
		if (expand_obj_array(&minirt->cyl_cap, (void **)&minirt->cylinder,
				sizeof(*minirt->cylinder)) != MRT_OK)
			return (MRT_MALLOC);
	}
	current_cyl = &minirt->cylinder[minirt->cyl_count];
	ret = parse_cyl_data(split, current_cyl);
	if (ret != MRT_OK)
		return (ret);
	minirt->cyl_count++;
	return (ret);
}
