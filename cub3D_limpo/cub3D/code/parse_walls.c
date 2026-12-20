/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_walls.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: avieira- <avieira-@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 11:00:00 by avieira-          #+#    #+#             */
/*   Updated: 2026/12/20 11:00:00 by avieira-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "types.h"
#include "clean.h"
#include "parse.h"

static char	char_at(t_game *game, int32_t x, int32_t y)
{
	if (x < 0 || y < 0 || x >= game->map.width || y >= game->map.height)
		return (' ');
	return (game->map.grid[y][x]);
}

static bool	cell_leaks(t_game *game, int32_t x, int32_t y)
{
	return (char_at(game, x - 1, y) == ' ' || char_at(game, x + 1, y) == ' '
		|| char_at(game, x, y - 1) == ' ' || char_at(game, x, y + 1) == ' ');
}

static int32_t	check_closed(t_game *game)
{
	int32_t	x;
	int32_t	y;

	y = 0;
	while (y < game->map.height)
	{
		x = 0;
		while (x < game->map.width)
		{
			if (game->map.grid[y][x] == '0' && cell_leaks(game, x, y))
				return (error_msg("the map is not closed by walls"));
			x++;
		}
		y++;
	}
	return (0);
}

int32_t	validate_map(t_game *game)
{
	if (scan_map(game) == -1)
		return (-1);
	return (check_closed(game));
}
