/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: avieira- <avieira-@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 11:00:00 by avieira-          #+#    #+#             */
/*   Updated: 2026/12/20 11:00:00 by avieira-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mlx.h"
#include "types.h"
#include "clean.h"
#include "init.h"

static int32_t	frame_init(t_game *game)
{
	t_img	*frame;

	frame = &game->frame;
	frame->img = mlx_new_image(game->mlx_ptr, SCREEN_X, SCREEN_Y);
	if (frame->img == NULL)
		return (error_msg("cannot create the frame image"));
	frame->addr = mlx_get_data_addr(frame->img, &frame->bpp,
			&frame->l_len, &frame->endian);
	return (0);
}

int32_t	game_init(t_game *game)
{
	game->mlx_ptr = mlx_init();
	if (game->mlx_ptr == NULL)
		return (error_msg("mlx_init failed (is a display available?)"));
	game->win_ptr = mlx_new_window(game->mlx_ptr, SCREEN_X, SCREEN_Y, "cub3D");
	if (game->win_ptr == NULL)
		return (error_msg("cannot create the window"));
	if (frame_init(game) == -1 || textures_init(game) == -1)
		return (-1);
	return (0);
}

void	player_init(t_game *game, char dir, int32_t x, int32_t y)
{
	game->player.pos = vec_make(x + 0.5f, y + 0.5f);
	game->player.dir = vec_make(0, 0);
	if (dir == 'N')
		game->player.dir.y = -1;
	if (dir == 'S')
		game->player.dir.y = 1;
	if (dir == 'E')
		game->player.dir.x = 1;
	if (dir == 'W')
		game->player.dir.x = -1;
	game->cam.dir = vec_make(-game->player.dir.y * PLANE_LEN,
			game->player.dir.x * PLANE_LEN);
}
