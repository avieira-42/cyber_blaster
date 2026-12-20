/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_chars.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: avieira- <avieira-@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 11:00:00 by avieira-          #+#    #+#             */
/*   Updated: 2026/12/20 11:00:00 by avieira-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "types.h"
#include "clean.h"
#include "init.h"
#include "parse.h"

static bool	is_player(char c)
{
	return (c == 'N' || c == 'S' || c == 'E' || c == 'W');
}

static int32_t	scan_row(t_game *game, int32_t y)
{
	int32_t	x;
	int32_t	players;
	char	c;

	x = 0;
	players = 0;
	while (x < game->map.width)
	{
		c = game->map.grid[y][x];
		if (is_player(c))
		{
			player_init(game, c, x, y);
			game->map.grid[y][x] = '0';
			players++;
		}
		else if (c != '0' && c != '1' && c != ' ')
			return (-1);
		x++;
	}
	return (players);
}

int32_t	scan_map(t_game *game)
{
	int32_t	y;
	int32_t	players;
	int32_t	found;

	y = 0;
	players = 0;
	while (y < game->map.height)
	{
		found = scan_row(game, y);
		if (found == -1)
			return (error_msg("invalid character in the map"));
		players += found;
		y++;
	}
	if (players != 1)
		return (error_msg("the map needs exactly one player (N, S, E or W)"));
	return (0);
}
