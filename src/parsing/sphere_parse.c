/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sphere_parse.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ejones <ejones.42angouleme@gmail.com>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/19 08:50:45 by dlanehar          #+#    #+#             */
/*   Updated: 2026/12/14 17:44:16 by ejones           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

void	*ft_realloc(void *ptr, int old_size, int new_size)
{
	void	*new;

	new = ft_calloc(new_size, sizeof(ptr));
	if (!new)
		return (NULL);
	if (ptr)
	{
		if (old_size < new_size)
			ft_memcpy(new, ptr, old_size);
		else
			ft_memcpy(new, ptr, new_size);
		free(ptr);
	}
	return (new);
}

static t_errors	expand_check(t_tmp_data *minirt)
{
	if (minirt->sph_count == minirt->sph_cap)
	{
		if (4 > INT_MAX - minirt->sph_count)
			return (MRT_TOO_MANY_OBJS);
		if (expand_obj_array(&minirt->sph_cap, (void **)&minirt->sphere,
				sizeof(*minirt->sphere)) != MRT_OK)
			return (MRT_MALLOC);
	}
	return (MRT_OK);
}

t_errors	sphere_parse(char **split, t_tmp_data *minirt)
{
	int			i;
	t_errors	ret;

	i = 0;
	ret = expand_check(minirt);
	if (ret != MRT_OK)
		return (ret);
	ret = parse_coords(split[i], &minirt->sphere[minirt->sph_count].center,
			-DBL_MAX, DBL_MAX);
	if (ret != MRT_OK)
		return (ret);
	i++;
	ret = parse_positive_float(split[i], &minirt->sphere[minirt->sph_count].d);
	if (ret != MRT_OK)
		return (ret);
	i++;
	ret = parse_colours(split[i], &minirt->sphere[minirt->sph_count].rgb);
	if (ret == MRT_OUT_OF_BOUNDS)
		return (MRT_BAD_COLOUR);
	if (split[i + 1] != NULL)
		return (MRT_PARSE_LINE_ERR);
	minirt->sph_count++;
	return (ret);
}
