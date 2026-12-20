/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   column_render.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: avieira- <avieira-@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 11:00:00 by avieira-          #+#    #+#             */
/*   Updated: 2026/12/20 11:00:00 by avieira-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "types.h"
#include "render.h"

static void	column_init(t_column *col, float dist, int32_t x)
{
	if (dist < 0.0001f)
		dist = 0.0001f;
	col->x = x;
	col->height = (int32_t)(SCREEN_Y / dist);
	col->raw_start = SCREEN_Y / 2 - col->height / 2;
	col->start = col->raw_start;
	col->end = SCREEN_Y / 2 + col->height / 2;
	if (col->start < 0)
		col->start = 0;
	if (col->end > SCREEN_Y)
		col->end = SCREEN_Y;
}

static int32_t	tex_x_get(t_ray *ray, t_img *tex)
{
	int32_t	x;

	x = (int32_t)(ray->wall_x * tex->width);
	if (x >= tex->width)
		x = tex->width - 1;
	if ((ray->side == 0 && ray->dir.x < 0)
		|| (ray->side == 1 && ray->dir.y > 0))
		x = tex->width - x - 1;
	return (x);
}

static void	column_draw(t_img *frame, t_column *col, t_img *tex, int32_t tex_x)
{
	float	step;
	float	pos;
	int32_t	y;
	int32_t	tex_y;

	if (col->height <= 0)
		return ;
	step = (float)tex->height / col->height;
	pos = (col->start - col->raw_start) * step;
	y = col->start;
	while (y < col->end)
	{
		tex_y = (int32_t)pos;
		if (tex_y >= tex->height)
			tex_y = tex->height - 1;
		frame_pixel_put(frame, col->x, y, get_color(tex, tex_x, tex_y));
		pos += step;
		y++;
	}
}

void	column_render(t_img *frame, t_ray *ray, int32_t x, t_img *tex)
{
	t_column	col;

	column_init(&col, ray->final_len, x);
	column_draw(frame, &col, tex, tex_x_get(ray, tex));
}
