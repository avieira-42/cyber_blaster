#include <unistd.h>
#include "../libs/minilibx-linux/mlx.h"
#include "libft_math.h"
#include "types.h"
#include "update.h"
#include "init.h"

void	screen_init(t_game *game)
{
	game->mlx_ptr = mlx_init();
	game->win_ptr = mlx_new_window(game->mlx_ptr, SCREEN_X, SCREEN_Y, "doom_blade");
	game->t0 = time_get();
	time_delta_get(game);
	game->vd = 1 / u_rsqrt(game->map.width * game->map.width
			+ game->map.height * game->map.height);
	game->frame.img = mlx_new_image(game->mlx_ptr, SCREEN_X, SCREEN_Y);
	game->frame.addr = mlx_get_data_addr(
			game->frame.img, &game->frame.bpp, &game->frame.l_len,
				&game->frame.endian);
	if (game->frame.addr == NULL)
		return ;
}

void	player_init(t_game *game)
{
	game->player.dir = (t_vecf32){0.71, 0.71};
	game->player.ori = (t_vecf32){0, 0};
	game->player.dir_mod = 0;
	game->player.speed = 3;
	game->player.speed_mod = 1;
	game->player.mouse_mov = (t_vecf32){0, 0};
}

void	cam_init(t_cam *cam, t_player player)
{
	cam->dist = 1;
	cam->dist_mod = 0;
	cam->half_len = 10;
	cam->dir = (t_vecf32){-0.71, 0.71};
	cam->pos = vec_sum(player.pos,
				vec_scalar_mult(player.dir, cam->dist));
}

void	sprites_init(t_game *game)
{
	// WALLS
	game->ad_1 = sprite_sheet_init(game->mlx_ptr,
			"assets/sprites/xpm/tiles/ad_1/ad1_", 25, ".xpm");
	game->ad_1->dt = &game->dt;
	game->ad_1->sprites_per_frame = 3;
	game->ad_2 = sprite_sheet_init(game->mlx_ptr,
			"assets/sprites/xpm/tiles/ad_2/ad2_", 77, ".xpm");
	game->ad_2->dt = &game->dt;
	game->ad_2->sprites_per_frame = 3;
	game->wall = sprite_sheet_init(game->mlx_ptr,
			"assets/sprites/xpm/tiles/lab", 4, ".xpm");
	game->wall->sprites_per_frame = 0;
	game->floor = sprite_sheet_init(game->mlx_ptr,
			"assets/sprites/xpm/tiles/floor", 1, ".xpm");
	game->floor->sprites_per_frame = 0;
}

void	input_init(t_game *game)
{
	game->mouse_l = false;
}
