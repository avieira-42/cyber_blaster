/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: avieira- <avieira-@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 11:00:00 by avieira-          #+#    #+#             */
/*   Updated: 2026/12/20 11:00:00 by avieira-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "mlx.h"
#include "types.h"
#include "clean.h"
#include "init.h"
#include "input.h"
#include "parse.h"
#include "render.h"
#include "update.h"

static int	game_loop(t_game *game)
{
	player_update(game);
	render(game);
	return (0);
}

int	main(int argc, char **argv)
{
	t_game	game;

	if (argc != 2)
	{
		error_msg("usage: ./cub3D <map.cub>");
		return (1);
	}
	ft_bzero(&game, sizeof(t_game));
	if (parse(&game, argv[1]) == -1 || game_init(&game) == -1)
	{
		free_game(&game);
		return (1);
	}
	mlx_hook(game.win_ptr, KEY_PRESS, 1L << 0, key_pressed, &game);
	mlx_hook(game.win_ptr, KEY_RELEASE, 1L << 1, key_released, &game);
	mlx_hook(game.win_ptr, DESTROY_NOTIFY, 1L << 17, close_game, &game);
	mlx_loop_hook(game.mlx_ptr, game_loop, &game);
	mlx_loop(game.mlx_ptr);
	return (0);
}
