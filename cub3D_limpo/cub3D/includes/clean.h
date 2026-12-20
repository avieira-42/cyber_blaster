/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: avieira- <avieira-@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 11:00:00 by avieira-          #+#    #+#             */
/*   Updated: 2026/12/20 11:00:00 by avieira-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CLEAN_H
# define CLEAN_H

# include "types.h"

int32_t	error_msg(const char *msg);
void	free_game(t_game *game);
int		close_game(t_game *game);

#endif
