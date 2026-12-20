#include <unistd.h>
#include "render.h"
#include "ray_cast.h"

void	ray_draw(t_game *game, t_ray ray, int32_t x)
{
	if (ray.hit == true)
	{
		ray.hit_pos.x = (ray.p_pos.x + ray.dir.x * ray.final_len) * game->map.tile_x;
		ray.hit_pos.y = (ray.p_pos.y + ray.dir.y * ray.final_len) * game->map.tile_y;
		ray.color = RED;
	}
	else
	{
		ray.hit_pos.x = (ray.p_pos.x + ray.dir.x * game->cam.dist) * game->map.tile_x;
		ray.hit_pos.y = (ray.p_pos.y + ray.dir.y * game->cam.dist) * game->map.tile_y;
		ray.color = GREEN;
	}
	if (!ray.hit)
		return ;
	if (ray.orientation == NORTH)
		column_render(&game->frame, ray, x, game->wall_north);
	else if (ray.orientation == SOUTH)
		column_render(&game->frame, ray, x, game->wall_south);
	else if (ray.orientation == EAST)
		column_render(&game->frame, ray, x, game->wall_east);
	else if (ray.orientation == WEST)
		column_render(&game->frame, ray, x, game->wall_west);
}

void	fov_draw(t_game *game)
{
	int32_t		x;
	float		camera_x;
	t_ray		ray;
	x = 0;
	while(x < SCREEN_X)
	{
		camera_x = 2 * x / (float)SCREEN_X - 1;
		ray.dir.x = game->player.dir.x + game->cam.dir.x * camera_x;
		ray.dir.y = game->player.dir.y + game->cam.dir.y * camera_x;
		ray_cast(game, &ray);
		ray_draw(game, ray, x);
		x++;
	}
}
