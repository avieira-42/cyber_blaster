/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map.c                                        :+:      :+:    :+:   */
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

static int32_t	add_row(t_list **rows, char *line)
{
	t_list	*node;
	size_t	len;

	len = ft_strlen(line);
	if (len > 0 && line[len - 1] == '\n')
		line[len - 1] = '\0';
	node = ft_lstnew(line);
	if (node == NULL)
	{
		free(line);
		return (error_msg("memory allocation failed"));
	}
	ft_lstadd_back(rows, node);
	return (0);
}

static int32_t	read_rows(t_list **rows, int fd, char *line)
{
	bool	ended;

	ended = false;
	while (line != NULL)
	{
		if (line[0] == '\n')
		{
			ended = true;
			free(line);
		}
		else if (ended)
		{
			free(line);
			return (error_msg("empty line inside the map"));
		}
		else if (add_row(rows, line) == -1)
			return (-1);
		line = get_next_line(fd);
	}
	return (0);
}

static int32_t	fill_grid(t_game *game, t_list *rows)
{
	int32_t	y;
	char	*row;

	y = 0;
	while (rows != NULL)
	{
		row = ft_calloc(game->map.width + 1, sizeof(char));
		if (row == NULL)
			return (error_msg("memory allocation failed"));
		ft_memset(row, ' ', game->map.width);
		ft_memcpy(row, rows->content, ft_strlen(rows->content));
		game->map.grid[y] = row;
		rows = rows->next;
		y++;
	}
	return (0);
}

static int32_t	build_grid(t_game *game, t_list *rows)
{
	t_list	*node;
	int32_t	len;

	game->map.height = ft_lstsize(rows);
	game->map.width = 0;
	node = rows;
	while (node != NULL)
	{
		len = (int32_t)ft_strlen(node->content);
		if (len > game->map.width)
			game->map.width = len;
		node = node->next;
	}
	game->map.grid = ft_calloc(game->map.height + 1, sizeof(char *));
	if (game->map.grid == NULL)
		return (error_msg("memory allocation failed"));
	return (fill_grid(game, rows));
}

int32_t	parse_map(t_game *game, int fd, char *line)
{
	t_list	*rows;
	int32_t	status;

	rows = NULL;
	status = read_rows(&rows, fd, line);
	if (status == 0)
		status = build_grid(game, rows);
	ft_lstclear(&rows, free);
	return (status);
}
