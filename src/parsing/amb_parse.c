/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   amb_parse.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dlanehar <dlanehar@student.42angouleme.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/11 11:35:17 by dlanehar          #+#    #+#             */
/*   Updated: 2026/12/15 02:32:34 by dlanehar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

t_errors	amb_parse(char **split, t_tmp_data *minirt)
{
	int				i;
	t_errors		ret;
	t_lib_errors	lib_err;

	i = 0;
	lib_err = LIB_OK;
	if (!valid_float_number(split[i]))
		return (MRT_INVALID_NUM);
	minirt->ambient_light.ratio = ft_atof(split[i], &lib_err);
	if (lib_err != LIB_OK)
		return (MRT_OUT_OF_BOUNDS);
	if (minirt->ambient_light.ratio < 0 || minirt->ambient_light.ratio > 1)
		return (MRT_BAD_LIGHT_RATIO);
	i++;
	ret = do_colour_parsing(split[i], &minirt->ambient_light.rgb, i);
	if (ret != MRT_OK)
		return (ret);
	if (split[i + 1] != NULL)
		return (MRT_PARSE_LINE_ERR);
	minirt->alight_count++;
	if (minirt->alight_count > 1)
		return (MRT_INVALID_ALC);
	return (ret);
}
