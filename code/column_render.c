#include <stdbool.h>
#include "render.h"
#include "types.h"
#include "libft_math.h"

t_column	column_init(t_ray ray, t_player player, int32_t x)
{
	t_column	column;
	float		offset;

	// calculate perp_wall_dist
	/*if (ray.side == 0)
		ray.perp_wall_dist = (ray.p_map_pos.x - ray.p_pos.x
				+ (1 - ray.step_ori.x) / 2.0f) / ray.dir.x;
	else
		ray.perp_wall_dist = (ray.p_map_pos.y - ray.p_pos.y
				+ (1 - ray.step_ori.y) / 2.0f) / ray.dir.y;*/

	ray.perp_wall_dist = ray.final_len;
    if (ray.perp_wall_dist < 0.0001f)
        ray.perp_wall_dist = 0.0001f;

	//	calculate height of line to be drawn
    column.height = SCREEN_Y / ray.perp_wall_dist;
	column.old_start_y = 0;

	// calculate lowest and highest pixel to fill in current stripe
	column.end.x = x;
	column.start.x = x;
	//column.start.y = -column.height / 2 + player.mouse_mov.y / 2;
	//column.end.y = column.height / 2 + player.mouse_mov.y / 2;
	offset = player.mouse_mov.y / 2;
	column.start.y = SCREEN_Y / 2 - column.height / 2 + offset;
	column.end.y   = SCREEN_Y / 2 + column.height / 2 + offset;

	// WALL LIMIT RENDER FIX >>>>>
	column.old_start_y = column.start.y;
	if (column.start.y < 0)
		column.start.y = 0;
	if (column.end.y >= SCREEN_Y)
		column.end.y = SCREEN_Y - 1;
	// <<<<< WALL LIMIT RENDER FIX

	return (column);
}

void column_pixel_put(t_img *frame, t_ray ray,
        t_column column, const t_img *img)
{
    int32_t     i;
    int32_t     draw_start;
    int32_t     draw_end;
    float       y;
    float       x;
    float       text_pos;
    const float step = (float)img->height / (float)column.height;

    draw_start = column.start.y;
    draw_end = column.end.y;

    if (draw_start < 0)
        draw_start = 0;
    if (draw_end >= SCREEN_Y)
        draw_end = SCREEN_Y - 1;
    if (draw_start > draw_end)
        return;

    x = ray.wall_x * (float)img->width;
    if (x >= img->width)
        x = img->width - 1;

    if (ray.side == 0 && ray.dir.x > 0)
        x = img->width - x - 1;
    if (ray.side == 1 && ray.dir.y < 0)
        x = img->width - x - 1;

    text_pos = (draw_start - column.old_start_y) * step;

    i = draw_start;
    while (i <= draw_end)
    {
        y = (int32_t)text_pos;

        if (y < 0)
            y = 0;
        if (y >= img->height)
            y = img->height - 1;

        frame_pixel_put(frame, column.start.x, i,
            get_color(img, x, y));

        text_pos += step;
        i++;
    }
}

void	column_render(t_img *frame, t_ray ray, t_player player, int32_t x, t_img *img)
{
	t_column const	column = column_init(ray, player, x);

	column_pixel_put(frame, ray, column, img);
}
