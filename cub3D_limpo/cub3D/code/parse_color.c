/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_color.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: avieira- <avieira-@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 11:00:00 by avieira-          #+#    #+#             */
/*   Updated: 2026/12/20 11:00:00 by avieira-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "types.h"
#include "parse.h"

static int32_t	count_char(const char *s, char c)
{
	int32_t	count;

	count = 0;
	while (*s != '\0')
	{
		if (*s == c)
			count++;
		s++;
	}
	return (count);
}

static int32_t	color_component(const char *s)
{
	int32_t	value;
	int32_t	digits;

	while (*s == ' ' || *s == '\t')
		s++;
	value = 0;
	digits = 0;
	while (ft_isdigit(*s))
	{
		value = value * 10 + (*s - '0');
		digits++;
		s++;
	}
	while (*s == ' ' || *s == '\t')
		s++;
	if (digits == 0 || digits > 3 || *s != '\0' || value > 255)
		return (-1);
	return (value);
}

int32_t	parse_color(const char *value, int32_t *color)
{
	char	**part;
	int32_t	rgb[3];
	int32_t	i;
	int32_t	ok;

	if (count_char(value, ',') != 2)
		return (-1);
	part = ft_split(value, ',');
	if (part == NULL)
		return (-1);
	i = 0;
	while (i < 3 && part[i] != NULL)
	{
		rgb[i] = color_component(part[i]);
		i++;
	}
	ok = (i == 3 && part[3] == NULL);
	ok = (ok && rgb[0] >= 0 && rgb[1] >= 0 && rgb[2] >= 0);
	if (ok)
		*color = (rgb[0] << 16) | (rgb[1] << 8) | rgb[2];
	ft_free_matrix(part);
	if (!ok)
		return (-1);
	return (0);
}
