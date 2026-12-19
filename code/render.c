#include <unistd.h>
#include "render.h"
#include "ray_cast.h"

void	ray_draw(t_game *game, t_player player, t_ray ray, int32_t x)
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
	if (ray.wall == 1)
		column_render(&game->frame, ray, player, x, &game->ad_1->sheet[game->ad_1->i]);
	else if (ray.wall == 2)
		column_render(&game->frame, ray, player, x, &game->ad_2->sheet[game->ad_2->i]);
	else if (ray.wall == 3)
		column_render(&game->frame, ray, player, x, &game->wall->sheet[0]);
	else if (ray.wall == 4)
		column_render(&game->frame, ray, player, x, &game->wall->sheet[1]);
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
		ray_draw(game, game->player, ray, x);
		x++;
	}
}
