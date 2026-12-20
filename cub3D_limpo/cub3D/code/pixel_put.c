/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pixel_put.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: avieira- <avieira-@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 11:00:00 by avieira-          #+#    #+#             */
/*   Updated: 2026/12/20 11:00:00 by avieira-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "types.h"
#include "render.h"

void	frame_pixel_put(t_img *frame, int32_t x, int32_t y, int32_t color)
{
	char	*dst;

	if (x < 0 || x >= SCREEN_X || y < 0 || y >= SCREEN_Y)
		return ;
	dst = frame->addr + (y * frame->l_len + x * (frame->bpp / 8));
	*(int32_t *)dst = color;
}

int32_t	get_color(const t_img *image, int32_t x, int32_t y)
{
	if (x < 0 || x >= image->width || y < 0 || y >= image->height)
		return (0);
	return (*(int32_t *)(image->addr + y * image->l_len
		+ x * (image->bpp / 8)));
}
