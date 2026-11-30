/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scene_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dlanehar <dlanehar@student.42angouleme.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/15 18:02:20 by ejones            #+#    #+#             */
/*   Updated: 2026/11/30 13:23:12 by dlanehar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mini_rt.h"

bool	hit_object(t_object *obj, t_query *query)
{
	if (obj->type == OBJ_SPHERE)
		return (hit_sphere(&obj->data.sphere, query));
	else if (obj->type == OBJ_CYLINDER)
		return (hit_cylinder(&obj->data.cylinder, query));
	else if (obj->type == OBJ_PLANE)
		return (hit_plane(&obj->data.plane, query));
	return (false);
}

bool	hit_objects(t_objects *items, t_query *query)
{
	int			i;
	bool		hit_anything;
	t_hit		tmp;
	t_query		test;

	i = 0;
	hit_anything = hit_bvh(&items->bvh, query);
	test = *query;
	test.hit = &tmp;
	while (i < items->count)
	{
		if (items->objects[i].type == OBJ_PLANE
			&& hit_object(&items->objects[i], &test))
		{
			*query->hit = tmp;
			query->iv.max = tmp.t;
			test.iv.max = tmp.t;
			hit_anything = true;
		}
		++i;
	}
	return (hit_anything);
}

void	fill_tab(t_mlx *mlx, t_ray *ray, mlx_color *tab_col, int size)
{
	mlx_color	color;
	int			i;

	color = ray_color(mlx, *ray);
	i = 0;
	while (i < size)
	{
		tab_col[i] = color;
		++i;
	}
}
