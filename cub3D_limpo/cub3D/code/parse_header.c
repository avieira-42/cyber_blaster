/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_header.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: avieira- <avieira-@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 11:00:00 by avieira-          #+#    #+#             */
/*   Updated: 2026/12/20 11:00:00 by avieira-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "types.h"
#include "clean.h"
#include "parse.h"

static bool	is_blank(const char *line)
{
	while (*line == ' ' || *line == '\t' || *line == '\n')
		line++;
	return (*line == '\0');
}

static bool	header_done(t_game *game)
{
	int32_t	i;

	i = 0;
	while (i < TEX_COUNT)
	{
		if (game->tex_path[i] == NULL)
			return (false);
		i++;
	}
	return (game->floor_color != -1 && game->ceiling_color != -1);
}

static int32_t	header_error(t_game *game)
{
	if (header_done(game))
		return (error_msg("the file has no map"));
	return (error_msg("a texture or a color element is missing"));
}

int32_t	parse_header(t_game *game, int fd, char **line)
{
	*line = get_next_line(fd);
	while (*line != NULL)
	{
		if (!is_blank(*line))
		{
			if (header_done(game))
				return (0);
			if (parse_element(game, *line) == -1)
			{
				free(*line);
				*line = NULL;
				return (-1);
			}
		}
		free(*line);
		*line = get_next_line(fd);
	}
	return (header_error(game));
}
