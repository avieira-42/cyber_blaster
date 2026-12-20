#ifndef INIT_H
#define INIT_H

#include "types.h"

void	screen_init(t_game *game);
void	map_init(t_game *game);
void	player_init(t_game *game);
void	cam_init(t_cam *cam, t_player player);
void	sprites_init(t_game *game);
t_img   *sprite_sheet_init(void *mlx, char *file_path);

#endif
