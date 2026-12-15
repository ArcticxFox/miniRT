/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cam_parse.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dlanehar <dlanehar@student.42angouleme.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/11 12:04:24 by dlanehar          #+#    #+#             */
/*   Updated: 2026/12/15 02:09:35 by dlanehar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

void	init_camera_basis(t_camera *cam, t_vec rawnov)
{
	t_vec	world_up;

	cam->forward = rawnov;
	world_up = (t_vec){0, 1, 0};
	if (fabs(dot(cam->forward, world_up)) > 0.999)
		world_up = (t_vec){0, 0, 1};
	cam->right = normalize(cross(world_up, cam->forward));
	cam->up = cross(cam->forward, cam->right);
	return ;
}

static t_errors	check_fov(char *str, t_tmp_data *minirt)
{
	t_lib_errors	lib_err;

	lib_err = LIB_OK;
	if (!valid_number(str))
		return (MRT_INVALID_NUM);
	minirt->camera.fov = ft_atoi(str, &lib_err);
	if (lib_err != LIB_OK)
		return (MRT_OUT_OF_BOUNDS);
	if (minirt->camera.fov < 0 || minirt->camera.fov > 180)
		return (MRT_BAD_FOV);
	return (MRT_OK);
}

t_errors	cam_parse(char **split, t_tmp_data *minirt)
{
	int			i;
	t_errors	ret;

	i = 0;
	ret = parse_coords(split[i], &minirt->camera.origin, -DBL_MAX, DBL_MAX);
	if (ret != MRT_OK)
		return (ret);
	i++;
	ret = parse_nov(split[i], &minirt->camera.threed_nov);
	if (ret != MRT_OK)
		return (ret);
	init_camera_basis(&minirt->camera, minirt->camera.threed_nov);
	i++;
	ret = check_fov(split[i], minirt);
	if (ret != MRT_OK)
		return (ret);
	if (split[i + 1] != NULL)
		return (MRT_PARSE_LINE_ERR);
	minirt->cam_count++;
	if (minirt->cam_count > 1)
		return (MRT_INVALID_ALC);
	return (MRT_OK);
}
