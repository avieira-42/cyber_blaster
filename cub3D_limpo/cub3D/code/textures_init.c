/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures_init.c                                    :+:      :+:    :+:   */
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

static int32_t	texture_load(t_game *game, int32_t i)
{
	t_img	*tex;

	tex = &game->tex[i];
	tex->img = mlx_xpm_file_to_image(game->mlx_ptr, game->tex_path[i],
			&tex->width, &tex->height);
	if (tex->img == NULL || tex->width <= 0 || tex->height <= 0)
		return (error_msg("cannot load texture (a valid .xpm file is needed)"));
	tex->addr = mlx_get_data_addr(tex->img, &tex->bpp,
			&tex->l_len, &tex->endian);
	return (0);
}

int32_t	textures_init(t_game *game)
{
	int32_t	i;

	i = 0;
	while (i < TEX_COUNT)
	{
		if (texture_load(game, i) == -1)
			return (-1);
		i++;
	}
	return (0);
}
