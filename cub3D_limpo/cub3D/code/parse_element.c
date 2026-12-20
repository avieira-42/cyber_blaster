/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_element.c                                    :+:      :+:    :+:   */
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

static int32_t	token_len(const char *s)
{
	int32_t	len;

	len = 0;
	while (s[len] != '\0' && s[len] != ' ' && s[len] != '\t')
		len++;
	return (len);
}

static int32_t	element_id(const char *s, int32_t len)
{
	if (len == 2 && ft_strncmp(s, "NO", 2) == 0)
		return (NORTH);
	if (len == 2 && ft_strncmp(s, "SO", 2) == 0)
		return (SOUTH);
	if (len == 2 && ft_strncmp(s, "WE", 2) == 0)
		return (WEST);
	if (len == 2 && ft_strncmp(s, "EA", 2) == 0)
		return (EAST);
	if (len == 1 && s[0] == 'F')
		return (FLOOR_ID);
	if (len == 1 && s[0] == 'C')
		return (CEILING_ID);
	return (-1);
}

static int32_t	set_texture(t_game *game, int32_t id, const char *value)
{
	if (game->tex_path[id] != NULL)
		return (error_msg("duplicated texture element"));
	if (*value == '\0')
		return (error_msg("a texture path is missing"));
	game->tex_path[id] = ft_strdup(value);
	if (game->tex_path[id] == NULL)
		return (error_msg("memory allocation failed"));
	return (0);
}

static int32_t	set_color(t_game *game, int32_t id, const char *value)
{
	int32_t	*color;

	color = &game->floor_color;
	if (id == CEILING_ID)
		color = &game->ceiling_color;
	if (*color != -1)
		return (error_msg("duplicated color element"));
	if (parse_color(value, color) == -1)
		return (error_msg("invalid color, expected R,G,B in [0,255]"));
	return (0);
}

int32_t	parse_element(t_game *game, const char *line)
{
	char	*trimmed;
	char	*value;
	int32_t	id;
	int32_t	status;

	trimmed = ft_strtrim(line, " \t\n");
	if (trimmed == NULL)
		return (error_msg("memory allocation failed"));
	id = element_id(trimmed, token_len(trimmed));
	value = trimmed + token_len(trimmed);
	while (*value == ' ' || *value == '\t')
		value++;
	if (id == -1)
		status = error_msg("unknown identifier (or an element is missing)");
	else if (id < TEX_COUNT)
		status = set_texture(game, id, value);
	else
		status = set_color(game, id, value);
	free(trimmed);
	return (status);
}
