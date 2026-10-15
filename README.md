*This project has been created as part of the 42 curriculum by jkim2, sjoung.*

# cub3D

## Description

cub3D is a small first-person maze renderer in the spirit of Wolfenstein 3D.
The program takes a scene description (`*.cub`) that names four wall
textures (one per facing: north, south, west, east), a floor color, a
ceiling color and an ASCII map, then draws the maze from the player's point
of view using ray-casting. Walls are textured according to the side they
face, the player moves with W/A/S/D and turns with the left/right arrows,
and ESC or the window's close button quits cleanly.

Any error in the scene file (missing or duplicated element, bad color,
unreadable texture, unclosed map, several players, ...) makes the program
print `Error` followed by an explanation and exit with status 1.

## Instructions

Requirements: `cc`, `make`, and either X11 development headers on Linux
(`libx11-dev`, `libxext-dev`) or the Xcode command line tools on macOS
(the Metal MiniLibX is compiled with `swiftc`).

```
make                            # builds libft, MiniLibX and ./cub3D
./cub3D maps/valid/subject.cub  # run from the project root
make clean / fclean / re
```

The Makefile detects the platform: `minilibx-linux` (X11) on Linux and the
Metal version (`minilibx_mms`) on macOS. Both live under `mlx/` as sources
and are built by their own Makefiles, the same rule the subject sets for
libft; their build output goes to `mlx/build.log`. The Metal copy carries
two small fixes for current Swift toolchains (its Makefile and one line of
`interface.swift`). On macOS the library
is dynamic and copied next to the executable, so run `./cub3D` from the
project root.

Scene file format (see `maps/valid/` for examples):

```
NO ./maps/textures/north.xpm
SO ./maps/textures/south.xpm
WE ./maps/textures/west.xpm
EA ./maps/textures/east.xpm
F 220,100,0
C 225,30,0

111111
100101
101001
1100N1
111111
```

Elements may come in any order and be separated by blank lines; the map
must come last, may contain spaces, and must be closed by walls. Exactly
one `N`, `S`, `E` or `W` marks the player start and facing.

Tests: `tests/run_maps.sh` runs every map in `maps/invalid/` (expects
`Error` and exit 1) and `maps/valid/` (expects a window); add `--leaks` to
check the error paths with valgrind (Linux) or `leaks` (macOS). The
`maps/textures/bad/` files are deliberately broken XPMs used by those
tests.

## Resources

- Lode Vandevenne, *Raycasting* tutorial: https://lodev.org/cgtutor/raycasting.html
- 42 MiniLibX documentation: https://harm-smits.github.io/42docs/libs/minilibx
- Wolfenstein 3D (id Software, 1992) as the reference game
- The 42 cub3D subject (v12.0)

### AI usage

For parsing and setup, we made the design decisions and Claude (Anthropic)
helped implement them: the `.cub` parser and validation, the Makefile and
the MiniLibX setup, along with the test maps, their runner script and the
wall textures. We reviewed and tested the result.

Before submitting, Claude also checked the project against the subject;
the issues it found (A/D strafing, wall texture orientation) were fixed.
It also helped word this README.
