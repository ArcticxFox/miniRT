/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   plane_parse.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ejones <ejones.42angouleme@gmail.com>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/19 11:48:07 by dlanehar          #+#    #+#             */
/*   Updated: 2026/12/14 17:51:09 by ejones           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

t_errors	expand_obj_array(int *cap, void **obj, size_t size)
{
	if (!obj)
		return (MRT_MALLOC);
	*obj = ft_realloc(*obj, *cap * size, (*cap + 4) * size);
	if (!(*obj))
		return (MRT_MALLOC);
	*cap += 4;
	return (MRT_OK);
}

static int	parse_nov(char *str, t_vec *NOV)
{
	int		ret;

	ret = parse_coords(str, NOV, -1.0, 1.0);
	if (ret == MRT_OUT_OF_BOUNDS)
		return (MRT_BAD_NOV);
	return (ret);
}

static t_errors	expand_check(t_tmp_data *minirt)
{
	if (minirt->pl_count == minirt->pl_cap)
	{
		if (4 > INT_MAX - minirt->pl_count)
			return (MRT_TOO_MANY_OBJS);
		if (expand_obj_array(&minirt->pl_cap, (void **)&minirt->plane,
				sizeof(*minirt->plane)) != MRT_OK)
			return (MRT_MALLOC);
	}
	return (MRT_OK);
}

t_errors	plane_parse(char **split, t_tmp_data *minirt)
{
	int			i;
	t_errors	ret;

	i = 0;
	ret = expand_check(minirt);
	if (ret != MRT_OK)
		return (ret);
	ret = parse_coords(split[i], &minirt->plane[minirt->pl_count].point_in_py,
			-DBL_MAX, DBL_MAX);
	if (ret != MRT_OK)
		return (ret);
	i++;
	ret = parse_nov(split[i], &minirt->plane[minirt->pl_count].direction);
	if (ret != MRT_OK)
		return (ret);
	i++;
	ret = parse_colours(split[i], &minirt->plane[minirt->pl_count].rgb);
	if (ret == MRT_OUT_OF_BOUNDS)
		return (MRT_BAD_COLOUR);
	if (split[i + 1] != NULL)
		return (MRT_PARSE_LINE_ERR);
	minirt->pl_count++;
	return (ret);
}
