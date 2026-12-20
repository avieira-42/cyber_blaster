#include "types.h"
#include <stdio.h>
#include <stdlib.h>
#include "../libs/minilibx-linux/mlx.h"
#include "../libs/libft/include/libft.h"

static
void    stt_load_sprite(void *mlx_ptr, t_img *sprite, char *filepath)
{
    sprite->img = mlx_xpm_file_to_image(mlx_ptr, filepath,
			&sprite->width, &sprite->height);
    if (!sprite->img)
    {
        sprite->addr = NULL;
        return ;
    }
    sprite->addr = mlx_get_data_addr(sprite->img,
            &sprite->bpp, &sprite->l_len, &sprite->endian);
}

t_img	*sprite_sheet_init(void *mlx, char *file_path)
{
	t_img	*img;

	img = malloc(sizeof(t_img));
	stt_load_sprite(mlx, img, file_path);
	return (img);
}
