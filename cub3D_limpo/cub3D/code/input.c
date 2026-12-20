/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: avieira- <avieira-@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 11:00:00 by avieira-          #+#    #+#             */
/*   Updated: 2026/12/20 11:00:00 by avieira-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <X11/keysym.h>
#include "types.h"
#include "clean.h"
#include "input.h"

static void	key_set(t_game *game, int keysym, int32_t value)
{
	if (keysym == XK_w)
		game->keys.w = value;
	if (keysym == XK_s)
		game->keys.s = value;
	if (keysym == XK_a)
		game->keys.a = value;
	if (keysym == XK_d)
		game->keys.d = value;
	if (keysym == XK_Left)
		game->keys.left = value;
	if (keysym == XK_Right)
		game->keys.right = value;
}

int	key_pressed(int keysym, t_game *game)
{
	if (keysym == XK_Escape)
		close_game(game);
	key_set(game, keysym, 1);
	return (0);
}

int	key_released(int keysym, t_game *game)
{
	key_set(game, keysym, 0);
	return (0);
}
