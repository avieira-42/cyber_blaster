/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   types.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: avieira- <avieira-@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 11:00:00 by avieira-          #+#    #+#             */
/*   Updated: 2026/12/20 11:00:00 by avieira-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef TYPES_H
# define TYPES_H

# include <stddef.h>
# include <stdbool.h>
# include <stdint.h>
# include "libft_math.h"

/* Window size and gameplay constants. */
# define SCREEN_X 1920
# define SCREEN_Y 1024
# define PLANE_LEN 0.9375f
# define MOVE_SPEED 0.05f
# define ROT_SPEED 0.04f
# define WALL_MARGIN 0.2f
# define TEX_COUNT 4

/* The 6 elements of the .cub file. The first 4 are also the texture slots. */
typedef enum e_elem
{
	NORTH,
	SOUTH,
	WEST,
	EAST,
	FLOOR_ID,
	CEILING_ID
}	t_elem;

typedef struct s_img
{
	void	*img;
	char	*addr;
	int32_t	bpp;
	int32_t	l_len;
	int32_t	endian;
	int32_t	width;
	int32_t	height;
}	t_img;

/* Pressed keys: 1 while the key is held down, 0 otherwise. */
typedef struct s_keys
{
	int32_t	w;
	int32_t	a;
	int32_t	s;
	int32_t	d;
	int32_t	left;
	int32_t	right;
}	t_keys;

/* dir is the camera plane: perpendicular to the player direction. */
typedef struct s_cam
{
	t_vecf32	dir;
}	t_cam;

typedef struct s_player
{
	t_vecf32	pos;
	t_vecf32	dir;
}	t_player;

/* One ray (one screen column) travelling through the grid (DDA). */
typedef struct s_ray
{
	t_vecf32	dir;
	t_vecf32	p_pos;
	t_veci32	p_map_pos;
	t_veci32	step_ori;
	t_vecf32	step_size;
	t_vecf32	ray_len;
	int32_t		side;
	int32_t		wall;
	float		wall_x;
	float		final_len;
	bool		hit;
}	t_ray;

typedef struct s_column
{
	int32_t	x;
	int32_t	start;
	int32_t	end;
	int32_t	raw_start;
	int32_t	height;
}	t_column;

typedef struct s_map
{
	char	**grid;
	int32_t	width;
	int32_t	height;
}	t_map;

typedef struct s_game
{
	t_cam		cam;
	t_player	player;
	t_map		map;
	t_keys		keys;
	void		*mlx_ptr;
	void		*win_ptr;
	t_img		frame;
	t_img		tex[TEX_COUNT];
	char		*tex_path[TEX_COUNT];
	int32_t		floor_color;
	int32_t		ceiling_color;
}	t_game;

#endif
