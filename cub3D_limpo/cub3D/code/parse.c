/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: avieira- <avieira-@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 11:00:00 by avieira-          #+#    #+#             */
/*   Updated: 2026/12/20 11:00:00 by avieira-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <errno.h>
#include <fcntl.h>
#include <string.h>
#include <unistd.h>
#include "libft.h"
#include "types.h"
#include "clean.h"
#include "parse.h"

static int32_t	check_extension(const char *path)
{
	size_t	len;

	len = ft_strlen(path);
	if (len < 5 || ft_strcmp(path + len - 4, ".cub") != 0)
		return (error_msg("the map file must have the .cub extension"));
	return (0);
}

static void	drain_fd(int fd)
{
	char	*line;

	line = get_next_line(fd);
	while (line != NULL)
	{
		free(line);
		line = get_next_line(fd);
	}
}

int32_t	parse(t_game *game, char *path)
{
	int		fd;
	char	*line;
	int32_t	status;

	game->floor_color = -1;
	game->ceiling_color = -1;
	if (check_extension(path) == -1)
		return (-1);
	fd = open(path, O_RDONLY);
	if (fd < 0)
		return (error_msg(strerror(errno)));
	line = NULL;
	status = parse_header(game, fd, &line);
	if (status == 0)
		status = parse_map(game, fd, line);
	drain_fd(fd);
	close(fd);
	if (status == 0)
		status = validate_map(game);
	return (status);
}
