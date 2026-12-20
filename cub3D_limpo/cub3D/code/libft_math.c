/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   libft_math.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: avieira- <avieira-@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 11:00:00 by avieira-          #+#    #+#             */
/*   Updated: 2026/12/20 11:00:00 by avieira-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <math.h>
#include "libft_math.h"

float	ft_abs(float n)
{
	if (n < 0)
		return (-n);
	return (n);
}

t_vecf32	vec_make(float x, float y)
{
	t_vecf32	vec;

	vec.x = x;
	vec.y = y;
	return (vec);
}

t_vecf32	vec_sum(t_vecf32 a, t_vecf32 b)
{
	return (vec_make(a.x + b.x, a.y + b.y));
}

t_vecf32	vec_scalar_mult(t_vecf32 vec, float scalar)
{
	return (vec_make(vec.x * scalar, vec.y * scalar));
}

t_vecf32	vec_rotate(t_vecf32 vec, float angle)
{
	t_vecf32	result;

	result.x = vec.x * cosf(angle) - vec.y * sinf(angle);
	result.y = vec.x * sinf(angle) + vec.y * cosf(angle);
	return (result);
}
