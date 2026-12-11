/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_window.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ejones <ejones.42angouleme@gmail.com>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/09 16:44:46 by ejones            #+#    #+#             */
/*   Updated: 2026/12/11 14:49:38 by ejones           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mini_rt.h"

void	destroy_all(t_mlx *mlx)
{
	mlx_destroy_image(mlx->mlx, mlx->img);
	mlx_destroy_window(mlx->mlx, mlx->win);
	mlx_destroy_context(mlx->mlx);
}

static void	init_mlx_events(t_mlx *mlx)
{
	mlx_on_event(mlx->mlx, mlx->win, MLX_MOUSEDOWN, mouse_down, mlx);
	mlx_on_event(mlx->mlx, mlx->win, MLX_MOUSEUP, mouse_up, mlx);
	mlx_on_event(mlx->mlx, mlx->win, MLX_KEYDOWN, key_pressed, mlx);
	mlx_on_event(mlx->mlx, mlx->win, MLX_KEYUP, key_released, mlx);
	mlx_on_event(mlx->mlx, mlx->win, MLX_WINDOW_EVENT, window_hook, mlx);
}

static void	init_keys(t_keys *keys)
{
	keys->up = false;
	keys->down = false;
	keys->left = false;
	keys->right = false;
	keys->backwards = false;
	keys->forwards = false;
	keys->left_click = false;
	keys->right_click = false;
}

static mlx_window_create_info	init_info(void)
{
	mlx_window_create_info	info;

	info = (mlx_window_create_info){0};
	info.title = "My Ray Tracer";
	info.width = 1280;
	info.height = 720;
	info.is_resizable = false;
	return (info);
}

void	init_window(t_mlx *mlx)
{
	mlx->mlx = mlx_init();
	mlx->info = init_info();
	mlx->needs_redraw = 1;
	mlx->win = mlx_new_window(mlx->mlx, &mlx->info);
	mlx->img = mlx_new_image(mlx->mlx, mlx->info.width, mlx->info.height);
	mlx->last_time = get_time();
	init_keys(&mlx->keys);
	mlx->old_mouse_pos.x = 0;
	mlx->old_mouse_pos.y = 0;
	mlx->mode = MODE_CAMERA;
	mlx->render.samples = 4;
	camera_init(&mlx->scene.camera, mlx->info.width, mlx->info.height);
	init_mlx_events(mlx);
}
