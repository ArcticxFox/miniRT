/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mode_camera.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ejones <ejones.42angouleme@gmail.com>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/25 14:41:26 by ejones            #+#    #+#             */
/*   Updated: 2026/12/11 16:03:34 by ejones           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mini_rt.h"

void	camera_movement(t_mlx *mlx, double dt)
{
	double	speed;

	speed = 6.0;
	if (mlx->keys.up)
		mlx->scene.camera.origin = sub(mlx->scene.camera.origin,
				multiply_scalar(mlx->scene.camera.up, speed * dt));
	if (mlx->keys.down)
		mlx->scene.camera.origin = add(mlx->scene.camera.origin,
				multiply_scalar(mlx->scene.camera.up, speed * dt));
	if (mlx->keys.right)
		mlx->scene.camera.origin = add(mlx->scene.camera.origin,
				multiply_scalar(mlx->scene.camera.right, speed * dt));
	if (mlx->keys.left)
		mlx->scene.camera.origin = sub(mlx->scene.camera.origin,
				multiply_scalar(mlx->scene.camera.right, speed * dt));
	if (mlx->keys.forwards)
		mlx->scene.camera.origin = sub(mlx->scene.camera.origin,
				multiply_scalar(mlx->scene.camera.forward, speed * dt));
	if (mlx->keys.backwards)
		mlx->scene.camera.origin = add(mlx->scene.camera.origin,
				multiply_scalar(mlx->scene.camera.forward, speed * dt));
}

void	camera_mouse_rotate(t_mlx *mlx, double dx, double dy)
{
	double	sensitivity;
	double	yaw;
	double	pitch;
	t_quat	q_yaw;
	t_quat	q_pitch;

	sensitivity = fminf(1.5f, fmax(0.4, sqrtf(mlx->scene.camera.fov / 60.0f)));
	sensitivity *= 0.002f;
	yaw = dx * sensitivity;
	pitch = dy * sensitivity;
	q_yaw = quat_from_axis_angle((t_vec){0, 1, 0}, yaw);
	mlx->scene.camera.forward = quat_rotate_vec(q_yaw,
			mlx->scene.camera.forward);
	mlx->scene.camera.right = quat_rotate_vec(q_yaw, mlx->scene.camera.right);
	mlx->scene.camera.up = quat_rotate_vec(q_yaw, mlx->scene.camera.up);
	q_pitch = quat_from_axis_angle(mlx->scene.camera.right, pitch);
	mlx->scene.camera.forward = quat_rotate_vec(q_pitch,
			mlx->scene.camera.forward);
	mlx->scene.camera.up = quat_rotate_vec(q_pitch, mlx->scene.camera.up);
	mlx->scene.camera.forward = normalize(mlx->scene.camera.forward);
	mlx->scene.camera.right = normalize(mlx->scene.camera.right);
	mlx->scene.camera.up = normalize(mlx->scene.camera.up);
}

void	rotations(t_mlx *mlx, int mouse_x, int mouse_y)
{
	int	dx;
	int	dy;

	if (mlx->keys.left_click)
	{
		dx = mouse_x - mlx->old_mouse_pos.x;
		dy = mouse_y - mlx->old_mouse_pos.y;
		camera_mouse_rotate(mlx, dx, dy);
		mlx->old_mouse_pos.x = mouse_x;
		mlx->old_mouse_pos.y = mouse_y;
	}
}

void	update_camera(t_mlx *mlx, double dt)
{
	int	mouse_x;
	int	mouse_y;


	mlx_mouse_get_pos(mlx->mlx, &mouse_x, &mouse_y);
	camera_movement(mlx, dt);
	rotations(mlx, mouse_x, mouse_y);
}
