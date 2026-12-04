*This project has been created as part of the 42 curriculum by achavier, lgervet.*

# cub3D

## Description

cub3D is a small first-person 3D engine written in C with the MiniLibX, inspired by
Wolfenstein 3D (id Software, 1992). It reads a `.cub` scene file (wall textures,
floor and ceiling colors, and a 2D grid map), validates it, and renders the maze in
real time using **ray casting**: one ray per screen column is traced through the grid
with the DDA algorithm, and the distance to the first wall gives the height of the
textured wall slice drawn in that column.

Main features:
- strict `.cub` parser with explicit error messages (`Error\n<message>` on stderr);
- textured walls (a different texture for each facing direction), floor/ceiling colors;
- smooth, frame-rate independent movement (delta time), held keys, window focus handling;
- clean exit on ESC and on the window close button, no memory leaks.

## Instructions

### Requirements
Linux with an X11 server (XWayland works), `cc`, `make`, and the X11 development headers:

```bash
sudo dnf install gcc make libX11-devel libXext-devel      # Fedora
sudo apt install gcc make libx11-dev libxext-dev          # Debian/Ubuntu
```

The MiniLibX sources are included in `libs/mlx/` and built by the Makefile. The
project does not link on macOS (no `Xext`).

### Build
```bash
make          # builds ./cub3D
make clean | make fclean | make re
```

### Run
```bash
./cub3D maps/demo/demo.cub
```
Run the program from the repository root: texture paths in `.cub` files are relative
to the current directory. More valid scenes are generated in `maps/valid/` by
`bash tests/gen_maps.sh`.

### Controls
| Key | Action |
|---|---|
| W / S | move forward / backward |
| A / D | strafe left / right |
| ← / → | turn left / right |
| ESC or window close button | quit |

### Scene file (`.cub`)
A file has two zones, in this order: the **elements** zone, then the **map**.

```text
NO ./textures/wall_n.xpm
SO ./textures/wall_s.xpm
WE ./textures/wall_w.xpm
EA ./textures/wall_e.xpm

F 220,100,0
C 225,30,0

111111
100101
101001
1100N1
111111
```
- The six elements (`NO SO WE EA F C`) may come in any order and be separated by
  empty lines. Each must appear exactly once.
- The map is always last. Map characters: `0` floor, `1` wall, `N`/`S`/`E`/`W` player
  spawn and orientation (exactly one), space = void.


## Resources

- Lode Vandevenne, *Raycasting* tutorial: https://lodev.org/cgtutor/raycasting.html
- `man 2 open`, `man 3 exit`; Valgrind and GDB manuals.
- MiniLibX man pages and sources.

### AI usage

AI tools were used throughout the project.

- **Planning and learning**: the project roadmap was written with Claude and used as our course material on ray casting,
  DDA, the MiniLibX and the game loop.
- **Tests**: Claude was used to generate batch testers as shell scripts.
- **Debugging and checks**: Claude Code ran test series and made report for us, making it faster to find bugs and their causes.
- **Code and docs**: Claude Code was used throughout the project to find and fix some edge cases. In rare cases it was used to write pseudo-code when we needed help with respecting the norm. Finally, we delegated it the normalization of all files to LF line endings (`.gitattributes`).
