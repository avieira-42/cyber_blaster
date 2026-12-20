/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: avieira- <avieira-@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 11:00:00 by avieira-          #+#    #+#             */
/*   Updated: 2026/12/20 11:00:00 by avieira-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSE_H
# define PARSE_H

# include "types.h"

int32_t	parse(t_game *game, char *path);
int32_t	parse_header(t_game *game, int fd, char **line);
int32_t	parse_element(t_game *game, const char *line);
int32_t	parse_color(const char *value, int32_t *color);
int32_t	parse_map(t_game *game, int fd, char *line);
int32_t	scan_map(t_game *game);
int32_t	validate_map(t_game *game);

#endif
