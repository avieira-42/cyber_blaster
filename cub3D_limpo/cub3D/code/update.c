/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   update.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: avieira- <avieira-@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 11:00:00 by avieira-          #+#    #+#             */
/*   Updated: 2026/12/20 11:00:00 by avieira-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <math.h>
#include "types.h"
#include "update.h"

static bool	is_wall(t_game *game, float x, float y)
{
	int32_t	cx;
	int32_t	cy;

	cx = (int32_t)x;
	cy = (int32_t)y;
	if (x < 0 || y < 0 || cx >= game->map.width || cy >= game->map.height)
		return (true);
	return (game->map.grid[cy][cx] != '0');
}

static t_vecf32	move_vector(t_game *game)
{
	t_vecf32	move;
	t_vecf32	right;
	float		len;

	right = vec_make(-game->player.dir.y, game->player.dir.x);
	move = vec_scalar_mult(game->player.dir, game->keys.w - game->keys.s);
	move = vec_sum(move, vec_scalar_mult(right, game->keys.d - game->keys.a));
	len = sqrtf(move.x * move.x + move.y * move.y);
	if (len > 1.0f)
		move = vec_scalar_mult(move, 1.0f / len);
	return (vec_scalar_mult(move, MOVE_SPEED));
}

static void	move_player(t_game *game)
{
	t_vecf32	move;
	t_vecf32	*pos;
	float		margin;

	move = move_vector(game);
	pos = &game->player.pos;
	margin = WALL_MARGIN;
	if (move.x < 0)
		margin = -WALL_MARGIN;
	if (!is_wall(game, pos->x + move.x + margin, pos->y))
		pos->x += move.x;
	margin = WALL_MARGIN;
	if (move.y < 0)
		margin = -WALL_MARGIN;
	if (!is_wall(game, pos->x, pos->y + move.y + margin))
		pos->y += move.y;
}

static void	rotate_player(t_game *game)
{
	float	angle;

	angle = (game->keys.right - game->keys.left) * ROT_SPEED;
	if (angle == 0)
		return ;
	game->player.dir = vec_rotate(game->player.dir, angle);
	game->cam.dir = vec_rotate(game->cam.dir, angle);
}

void	player_update(t_game *game)
{
	move_player(game);
	rotate_player(game);
}
