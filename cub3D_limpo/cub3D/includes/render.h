/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: avieira- <avieira-@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 11:00:00 by avieira-          #+#    #+#             */
/*   Updated: 2026/12/20 11:00:00 by avieira-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RENDER_H
# define RENDER_H

# include "types.h"

void	render(t_game *game);
void	column_render(t_img *frame, t_ray *ray, int32_t x, t_img *tex);
void	frame_pixel_put(t_img *frame, int32_t x, int32_t y, int32_t color);
int32_t	get_color(const t_img *image, int32_t x, int32_t y);

#endif
