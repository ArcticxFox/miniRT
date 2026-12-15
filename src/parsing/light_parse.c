/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   light_parse.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dlanehar <dlanehar@student.42angouleme.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/19 08:01:09 by dlanehar          #+#    #+#             */
/*   Updated: 2026/12/15 02:32:13 by dlanehar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

t_errors	check_brightness(char *str, t_tmp_data *minirt)
{
	t_lib_errors	lib_err;

	lib_err = LIB_OK;
	if (!valid_float_number(str))
		return (MRT_INVALID_NUM);
	minirt->light.brightness = ft_atof(str, &lib_err);
	if (lib_err != LIB_OK)
		return (MRT_OUT_OF_BOUNDS);
	if (minirt->light.brightness < 0 || minirt->light.brightness > 1)
		return (MRT_BAD_BRIGHTNESS);
	return (MRT_OK);
}

t_errors	light_parse(char **split, t_tmp_data *minirt)
{
	int			i;
	t_errors	ret;

	i = 0;
	ret = parse_coords(split[i], &minirt->light.lightpoint, -DBL_MAX, DBL_MAX);
	if (ret != MRT_OK)
		return (ret);
	i++;
	ret = check_brightness(split[i], minirt);
	if (ret != MRT_OK)
		return (ret);
	i++;
	ret = do_colour_parsing(split[i], &minirt->light.rgb, i);
	if (ret != MRT_OK)
		return (ret);
	if (split[i + 1] != NULL)
		return (MRT_PARSE_LINE_ERR);
	minirt->light_count++;
	if (minirt->light_count > 1)
		return (MRT_INVALID_ALC);
	return (MRT_OK);
}
