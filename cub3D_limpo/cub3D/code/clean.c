/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: avieira- <avieira-@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 11:00:00 by avieira-          #+#    #+#             */
/*   Updated: 2026/12/20 11:00:00 by avieira-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <unistd.h>
#include "libft.h"
#include "mlx.h"
#include "clean.h"

int32_t	error_msg(const char *msg)
{
	ft_putendl_fd("Error", 2);
	ft_putendl_fd((char *)msg, 2);
	return (-1);
}

static void	free_grid(t_map *map)
{
	int32_t	y;

	if (map->grid == NULL)
		return ;
	y = 0;
	while (map->grid[y] != NULL)
	{
		free(map->grid[y]);
		y++;
	}
	free(map->grid);
}

static void	free_textures(t_game *game)
{
	int32_t	i;

	i = 0;
	while (i < TEX_COUNT)
	{
		if (game->tex[i].img != NULL)
			mlx_destroy_image(game->mlx_ptr, game->tex[i].img);
		free(game->tex_path[i]);
		i++;
	}
}

void	free_game(t_game *game)
{
	free_textures(game);
	free_grid(&game->map);
	if (game->frame.img != NULL)
		mlx_destroy_image(game->mlx_ptr, game->frame.img);
	if (game->win_ptr != NULL)
		mlx_destroy_window(game->mlx_ptr, game->win_ptr);
	if (game->mlx_ptr != NULL)
	{
		mlx_destroy_display(game->mlx_ptr);
		free(game->mlx_ptr);
	}
}

int	close_game(t_game *game)
{
	free_game(game);
	exit(0);
	return (0);
}
