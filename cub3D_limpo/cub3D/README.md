*This project has been created as part of the 42 curriculum by benes-al, avieira-.*

# cub3D

## Description

cub3D is a small first-person 3D viewer inspired by Wolfenstein 3D. It renders
a maze from a 2D map using **raycasting**, with the MiniLibX graphics library
and the C language.

The program reads a scene description file (`.cub`), validates it, opens a
window and lets the player walk through the maze.

Overview of the mandatory part:

- **Parsing**: the `.cub` file defines one texture per wall orientation
  (`NO`, `SO`, `WE`, `EA`), the floor colour (`F`) and the ceiling colour (`C`)
  as `R,G,B`, followed by the map. Elements may come in any order. The map
  uses `0` (empty), `1` (wall) and one of `N`, `S`, `E`, `W` (player start
  position and orientation). The map must be closed by walls and may contain
  spaces. Any configuration error ends the program with `Error\n` followed by
  an explicit message.
- **Raycasting**: one ray per screen column, using the DDA algorithm and a
  camera plane. The perpendicular wall distance avoids the fisheye effect.
  The wall texture depends on which face was hit (north, south, east, west).
- **Controls**:
  - `W` `A` `S` `D`: move forward, left, backward, right.
  - `←` `→`: rotate the view left and right.
  - `ESC` or the window's red cross: quit the program cleanly.
- **Memory**: every allocation is freed on exit, including on error paths.

## Instructions

### Requirements

- Linux with X11 (`libx11-dev`, `libxext-dev`, `libbsd-dev`)
- `cc`, `make`

MiniLibX and libft are included in `libs/`.

### Compilation

```bash
make          # builds libft, MiniLibX and the ./cub3D executable
make clean    # removes object files
make fclean   # removes object files, libraries and the executable
make re       # fclean + all
```

### Execution

```bash
./cub3D maps/valid_subject.cub
```

The argument must be a file with the `.cub` extension. Texture paths in the
`.cub` file are relative to the directory where the program is launched.

Example of a scene file:

```
NO ./assets/textures/north.xpm
SO ./assets/textures/south.xpm
WE ./assets/textures/west.xpm
EA ./assets/textures/east.xpm

F 220,100,0
C 225,30,0

        1111111111111111111111111
        1000000000110000000000001
        1011000001110000000000001
        1001000000000000000000001
111111111011000001110000000000001
100000000011000001110111111111111
11110111111111011100000010001
11110111111111011101010010001
11000000110101011100000010001
10000000000000001100000010001
10000000000000001101010010001
11000001110101011111011110N0111
11110111 1110101 101111010001
11111111 1111111 111111111111
```

### Testing

- `maps/valid_*.cub`: valid maps with the four spawn orientations.
- `maps/invalid/`: invalid files (open map, duplicate or missing element,
  wrong colour values, missing texture, bad characters, etc.). Each one must
  print `Error` and an explanation, and exit without leaks.

```bash
for f in maps/invalid/*; do ./cub3D "$f"; done
valgrind --leak-check=full ./cub3D maps/valid_small.cub
```

### Project structure

```
code/       source files
includes/   headers
libs/       libft and MiniLibX
assets/     wall textures (.xpm)
maps/       example and test maps
```

## Resources

- [Lode's Computer Graphics Tutorial: Raycasting](https://lodev.org/cgtutor/raycasting.html)
- MiniLibX documentation and man pages (`libs/minilibx-linux/man`)
- The cub3D subject from the 42 curriculum
- Wikipedia: *Ray casting* and *Digital differential analyzer (graphics algorithm)*

### Use of AI

AI (Claude) was used as a support tool in this project, for the following
tasks:

- **Code completion**: the raycasting engine, the movement and the original
  structure were developed by the authors. AI was used to help writing the `.cub` 
  parser (textures, colours, map), the map
  validation (closed map, single player) and the error handling and the cleanup
  of all allocated memory.
- **Fixes and Norm**: refactoring to respect the 42 Norm, correcting the
  texture orientation, and removing functions not allowed by the subject.
- **Testing**: generation of the valid and invalid test maps.
- **Learning**: step-by-step explanations of the raycasting concepts and of
  the code, so that the authors could review and understand every part.

The authors reviewed, tested and are able to explain all the code submitted.
