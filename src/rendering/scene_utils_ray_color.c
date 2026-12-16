/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scene_utils_ray_color.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ejones <ejones.42angouleme@gmail.com>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 13:19:05 by dlanehar          #+#    #+#             */
/*   Updated: 2026/12/16 13:02:32 by ejones           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mini_rt.h"

static t_ambient_rgb	set_amb_light_value(t_hit *hit, t_mlx *mlx)
{
	t_ambient_rgb	tmp;

	tmp.a_red = hit->color.r * mlx->scene.ambient_light.rgb.r
		* mlx->scene.ambient_light.ratio / 255;
	tmp.a_green = hit->color.g * mlx->scene.ambient_light.rgb.g
		* mlx->scene.ambient_light.ratio / 255;
	tmp.a_blue = hit->color.b * mlx->scene.ambient_light.rgb.b
		* mlx->scene.ambient_light.ratio / 255;
	return (tmp);
}

static mlx_color	set_colour_value(t_ambient_rgb *amb, t_hit *hit, double *d)
{
	double	red;
	double	green;
	double	blue;

	red = amb->a_red + hit->color.r * *d;
	green = amb->a_green + hit->color.g * *d;
	blue = amb->a_blue + hit->color.b * *d;
	if (red > 255)
		red = 255;
	if (green > 255)
		green = 255;
	if (blue > 255)
		blue = 255;
	return ((mlx_color){.r = (uint8_t)red, .g = (uint8_t)green,
		.b = (uint8_t)blue, .a = 255});
}

static mlx_color	obj_clr(t_mlx *mlx, t_hit *hit, t_hit *s_hit, t_query *qry)
{
	t_vec			to_light;
	t_vec			light_dir;
	double			light_distance;
	double			diffuse;
	t_ambient_rgb	amb_light;

	*hit = *qry->hit;
	amb_light = set_amb_light_value(hit, mlx);
	light_dir = normalize(sub(mlx->scene.light.lightpoint, hit->point));
	diffuse = fmax(0.0f, dot(hit->normal, light_dir));
	if (diffuse > 0.0f)
	{
		qry->ray.origin = add(hit->point, multiply_scalar(hit->normal, 0.001));
		to_light = sub(mlx->scene.light.lightpoint, qry->ray.origin);
		light_dir = normalize(to_light);
		light_distance = vec_lenght(to_light);
		qry->iv = (t_interval){0.001f, light_distance - 0.001f};
		qry->hit = s_hit;
		qry->ray.dir = light_dir;
		if (hit_objects(&mlx->scene.items, qry))
			diffuse = 0.0;
	}
	diffuse *= mlx->scene.light.brightness;
	return (set_colour_value(&amb_light, hit, &diffuse));
}

mlx_color	ray_color(t_mlx *mlx, t_ray ray)
{
	double	a;
	t_hit	hit;
	t_hit	shadow_hit;
	t_vec	unit_direction;
	t_query	query;

	query.iv = (t_interval){0.001f, INFINITY};
	query.ray = ray;
	query.hit = &hit;
	if (hit_objects(&mlx->scene.items, &query))
	{
		return (obj_clr(mlx, &hit, &shadow_hit, &query));
	}
	unit_direction = normalize(ray.dir);
	a = 0.5 * (unit_direction.y + 1.0);
	return ((mlx_color){
		.r = (uint8_t)((1.0 - a) * 255 + a * 127),
		.g = (uint8_t)((1.0 - a) * 255 + a * 178),
		.b = (uint8_t)((1.0 - a) * 255 + a * 255),
		.a = 255
	});
}
