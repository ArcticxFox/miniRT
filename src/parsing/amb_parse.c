/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   amb_parse.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ejones <ejones.42angouleme@gmail.com>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/11 11:35:17 by dlanehar          #+#    #+#             */
/*   Updated: 2026/12/11 16:50:23 by ejones           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

t_errors	amb_parse(char **split, t_tmp_data *minirt)
{
	int			i;
	t_errors	ret;

	i = 0;
	if (!valid_float_number(split[i]))
		return (MRT_INVALID_NUM);
	minirt->ambient_light.ratio = ft_atof(split[i]);
	if (minirt->ambient_light.ratio < 0 || minirt->ambient_light.ratio > 1)
		return (MRT_BAD_LIGHT_RATIO);
	i++;
	ret = parse_colours(split[i], &minirt->ambient_light.rgb);
	if (ret == MRT_OUT_OF_BOUNDS)
		ret = MRT_BAD_COLOUR;
	if (split[i + 1] != NULL)
		return (MRT_PARSE_LINE_ERR);
	minirt->alight_count++;
	if (minirt->alight_count > 1)
		return (MRT_INVALID_ALC);
	return (ret);
}
