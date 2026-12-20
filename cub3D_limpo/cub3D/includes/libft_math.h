/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   libft_math.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: avieira- <avieira-@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 11:00:00 by avieira-          #+#    #+#             */
/*   Updated: 2026/12/20 11:00:00 by avieira-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LIBFT_MATH_H
# define LIBFT_MATH_H

typedef struct s_vecf32
{
	float	x;
	float	y;
}	t_vecf32;

typedef struct s_veci32
{
	int	x;
	int	y;
}	t_veci32;

float		ft_abs(float n);
t_vecf32	vec_make(float x, float y);
t_vecf32	vec_sum(t_vecf32 a, t_vecf32 b);
t_vecf32	vec_scalar_mult(t_vecf32 vec, float scalar);
t_vecf32	vec_rotate(t_vecf32 vec, float angle);

#endif
