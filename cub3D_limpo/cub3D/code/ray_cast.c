/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray_cast.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: avieira- <avieira-@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 11:00:00 by avieira-          #+#    #+#             */
/*   Updated: 2026/12/20 11:00:00 by avieira-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <math.h>
#include "types.h"
#include "ray_cast.h"

static void	ray_init_x(t_ray *ray)
{
	ray->step_size.x = 1e30f;
	if (ray->dir.x != 0)
		ray->step_size.x = ft_abs(1.0f / ray->dir.x);
	if (ray->dir.x < 0)
	{
		ray->step_ori.x = -1;
		ray->ray_len.x = (ray->p_pos.x - ray->p_map_pos.x) * ray->step_size.x;
	}
	else
	{
		ray->step_ori.x = 1;
		ray->ray_len.x = (ray->p_map_pos.x + 1.0f - ray->p_pos.x)
			* ray->step_size.x;
	}
}

static void	ray_init_y(t_ray *ray)
{
	ray->step_size.y = 1e30f;
	if (ray->dir.y != 0)
		ray->step_size.y = ft_abs(1.0f / ray->dir.y);
	if (ray->dir.y < 0)
	{
		ray->step_ori.y = -1;
		ray->ray_len.y = (ray->p_pos.y - ray->p_map_pos.y) * ray->step_size.y;
	}
	else
	{
		ray->step_ori.y = 1;
		ray->ray_len.y = (ray->p_map_pos.y + 1.0f - ray->p_pos.y)
			* ray->step_size.y;
	}
}

static void	ray_step(t_ray *ray)
{
	if (ray->ray_len.x < ray->ray_len.y)
	{
		ray->final_len = ray->ray_len.x;
		ray->ray_len.x += ray->step_size.x;
		ray->p_map_pos.x += ray->step_ori.x;
		ray->side = 0;
	}
	else
	{
		ray->final_len = ray->ray_len.y;
		ray->ray_len.y += ray->step_size.y;
		ray->p_map_pos.y += ray->step_ori.y;
		ray->side = 1;
	}
}

static void	ray_finish(t_ray *ray)
{
	t_vecf32	hit;

	hit = vec_sum(ray->p_pos, vec_scalar_mult(ray->dir, ray->final_len));
	if (ray->side == 0)
	{
		ray->wall_x = hit.y - floorf(hit.y);
		ray->wall = EAST;
		if (ray->dir.x > 0)
			ray->wall = WEST;
	}
	else
	{
		ray->wall_x = hit.x - floorf(hit.x);
		ray->wall = SOUTH;
		if (ray->dir.y > 0)
			ray->wall = NORTH;
	}
}

void	ray_cast(t_game *game, t_ray *ray)
{
	ray->p_pos = game->player.pos;
	ray->p_map_pos.x = (int32_t)ray->p_pos.x;
	ray->p_map_pos.y = (int32_t)ray->p_pos.y;
	ray->hit = false;
	ray->final_len = 0;
	ray_init_x(ray);
	ray_init_y(ray);
	while (!ray->hit)
	{
		ray_step(ray);
		if (ray->p_map_pos.x < 0 || ray->p_map_pos.y < 0
			|| ray->p_map_pos.x >= game->map.width
			|| ray->p_map_pos.y >= game->map.height)
			return ;
		if (game->map.grid[ray->p_map_pos.y][ray->p_map_pos.x] != '0')
			ray->hit = true;
	}
	ray_finish(ray);
}
