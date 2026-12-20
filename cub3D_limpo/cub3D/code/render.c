/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: avieira- <avieira-@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 11:00:00 by avieira-          #+#    #+#             */
/*   Updated: 2026/12/20 11:00:00 by avieira-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mlx.h"
#include "types.h"
#include "ray_cast.h"
#include "render.h"

static void	background_draw(t_game *game)
{
	int32_t	x;
	int32_t	y;
	int32_t	color;

	y = 0;
	while (y < SCREEN_Y)
	{
		color = game->ceiling_color;
		if (y >= SCREEN_Y / 2)
			color = game->floor_color;
		x = 0;
		while (x < SCREEN_X)
		{
			frame_pixel_put(&game->frame, x, y, color);
			x++;
		}
		y++;
	}
}

static void	fov_draw(t_game *game)
{
	int32_t	x;
	float	camera_x;
	t_ray	ray;

	x = 0;
	while (x < SCREEN_X)
	{
		camera_x = 2.0f * x / SCREEN_X - 1.0f;
		ray.dir.x = game->player.dir.x + game->cam.dir.x * camera_x;
		ray.dir.y = game->player.dir.y + game->cam.dir.y * camera_x;
		ray_cast(game, &ray);
		if (ray.hit)
			column_render(&game->frame, &ray, x, &game->tex[ray.wall]);
		x++;
	}
}

void	render(t_game *game)
{
	background_draw(game);
	fov_draw(game);
	mlx_put_image_to_window(game->mlx_ptr, game->win_ptr,
		game->frame.img, 0, 0);
}
