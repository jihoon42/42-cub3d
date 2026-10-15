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

## How it works

This section follows one frame from the player's position to the pixels, in
the order the code runs. Vectors are columns, $\mathbf{e}_1 = (1, 0)$, and

$$
R(\theta) = \begin{pmatrix} \cos\theta & -\sin\theta \\ \sin\theta & \cos\theta \end{pmatrix}
$$

is the matrix that rotates a vector by the angle $\theta$. Throughout,
$W$ and $H$ stand for `WIN_W` and `WIN_H` (1024 × 768).

### Coordinates and the player

The map is `grid[y][x]`: `x` grows to the right and `y` grows **downward**,
because row 0 is the first map line of the file. One cell is one unit of
length. The player's position $\mathbf{p} = (p_x, p_y)$ (`player.x`,
`player.y`) is a real point inside that grid; it starts at the centre of the
spawn cell, `(spawn_x + 0.5, spawn_y + 0.5)`.

The direction the player faces is a unit vector, stored through its angle
$\theta$ (`player.angle`):

$$
\mathbf{d}(\theta) = \begin{pmatrix} \cos\theta \\ \sin\theta \end{pmatrix} = R(\theta)\,\mathbf{e}_1 .
$$

Because $y$ points down, this frame is a mirror image of the usual
mathematical one, and $R(\theta)$ with $\theta > 0$ turns **clockwise** as
seen on the map. That fixes the spawn angles in `init_player`: east is
$\theta = 0$, south is $\pi/2$ (the vector $(0, 1)$ points down the map),
west is $\pi$, and north is $3\pi/2$ (the vector $(0, -1)$ points up). It
also fixes which arrow turns which way, below.

### Turning and moving (`hooks.c`, `move_player.c`)

The left and right arrows change the angle by $\mp 0.05$ rad per key event
(`on_key_press`). In vector terms this is $\mathbf{d} \leftarrow R(\pm 0.05)\,\mathbf{d}$,
and because $R(a)\,R(b) = R(a + b)$, rotating the vector and adding to the
angle are the same operation, so the code only stores the angle. Adding to
$\theta$ is a clockwise turn on the map, which is a turn to the player's
right; that is why the right arrow adds and the left arrow subtracts.

`move_player(game, a)` tries to move the player by `MOVE_SPEED` (0.08 cell)
along the direction $\mathbf{d}(a)$:

$$
\mathbf{p}' = \mathbf{p} + 0.08\,\mathbf{d}(a).
$$

The four movement keys choose $a$ relative to the facing angle: W uses
$a = \theta$ (forward, $\mathbf{d}$), S uses $\theta + \pi$ (backward,
$-\mathbf{d}$), A uses $\theta - \pi/2$ (strafe left, $R(-\pi/2)\,\mathbf{d}$)
and D uses $\theta + \pi/2$ (strafe right, $R(\pi/2)\,\mathbf{d}$).

The two components of the move are accepted separately. `can_move` checks the
four corners of a square of half-side `PLAYER_RADIUS` (0.2) around the
candidate position, first with the new $x$ and the old $y$, then the other
way round. Because each axis is tested on its own, walking into a wall at an
angle slides the player along it instead of stopping dead. Cells outside the
grid count as walls, and the parser guarantees that every walkable cell has
non-void neighbours, so the player can never reach the void.

### One ray per screen column (`raycast.c`)

The field of view is `FOV` $= \pi/3$ (60°). For screen column $x$,
`get_ray_angle` spreads the rays evenly in angle across it:

$$
\varphi(x) = \theta - \frac{\text{FOV}}{2} + \frac{x}{W}\,\text{FOV}, \qquad
\mathbf{r} = \begin{pmatrix} \cos\varphi \\ \sin\varphi \end{pmatrix} = R(\varphi)\,\mathbf{e}_1 .
$$

The centre column looks exactly along $\mathbf{d}$ and the edge columns look
30° to either side. The ray is the half-line

$$
\mathbf{p} + t\,\mathbf{r}, \qquad t \ge 0 .
$$

Since $|\mathbf{r}| = 1$, the parameter $t$ is the Euclidean distance
travelled along the ray. Everything below is measured in this $t$.

### Finding the wall (`dda.c`)

`dda` walks the ray through the grid one cell boundary at a time, so it can
never skip a cell. Moving along the ray by $t$ changes $x$ by $t\,r_x$, so two
consecutive vertical grid lines ($x$ = integer) are

$$
\Delta t_x = \frac{1}{|r_x|}
$$

apart in $t$; this is `delta_x` in the code. In the same way, two horizontal
grid lines are $\Delta t_y = 1/|r_y|$ apart, which is `delta_y`.
A component equal to zero gets a huge value (`DDA_INF`) so that axis is never
chosen. `init_step` computes `side_x` and `side_y`, the values of $t$ at
which the ray meets the *first* vertical and the *first* horizontal grid line
from $\mathbf{p}$, and the step directions `step_x`, `step_y` $= \pm 1$ from
the signs of $r_x$ and $r_y$.

`walk_dda` then repeats: whichever of `side_x`, `side_y` is smaller is the
next boundary the ray crosses. Advance it by its `delta`, move `map_x` or
`map_y` one cell in that direction, and record in `side` which kind of line
was crossed (0 for a vertical line, 1 for a horizontal one). It stops as soon
as the current cell is not walkable. The parser guarantees the map is closed,
so this always happens on a `1`, never at the edge of the grid.

The distance to the wall is the $t$ of the last crossing. Because the chosen
`side` value was already advanced past it, `make_hit` takes one `delta` back:
$t_{\text{hit}}$ = `side_x - delta_x` or `side_y - delta_y`, depending on
`side`. The hit point itself is

$$
\mathbf{h} = \mathbf{p} + t_{\text{hit}}\,\mathbf{r}
$$

(`hit.x`, `hit.y`); its fractional part is used later to choose the texture
column.

### Perpendicular distance and wall height (`cast_column`)

If walls were drawn with height proportional to $1/t_{\text{hit}}$, a flat wall
in front of the player would bulge in the middle: the columns near the screen
edges reach the same wall along a longer, slanted path, so they would draw it
smaller. This is the fisheye effect. What a flat screen shows is the depth
*along the viewing direction*, that is, the projection of $\mathbf{h} - \mathbf{p}$
onto $\mathbf{d}$:

$$
\text{perp} = (\mathbf{h} - \mathbf{p}) \cdot \mathbf{d}
            = t_{\text{hit}}\,(\mathbf{r} \cdot \mathbf{d})
            = t_{\text{hit}} \cos(\varphi - \theta),
$$

using that $\mathbf{r}$ and $\mathbf{d}$ are both unit vectors. In the code
this is the line `hit.distance *= cos(ray_angle - game->player.angle)`.

The wall is one unit tall. By similar triangles, a segment of height 1 at
depth $\text{perp}$ has, on a screen placed at depth 1, height
$1/\text{perp}$; scaled to the window this gives the wall height in pixels,

$$
h_{\text{wall}} = \frac{H}{\text{perp}} ,
$$

which is `line_height` in the code. The column is centred vertically: it
runs from `(WIN_H - line_height) / 2` for `line_height` pixels (`set_draw_range`), clamped to the window. Before the
walls are drawn, `render_frame` fills the top half of the frame with the
ceiling color and the bottom half with the floor color, so whatever a wall
column does not cover already has the right color.

### Which texture, which column (`texture_utils.c`, `draw_texture.c`)

The wall side comes from `side` and the sign of the ray. Crossing a vertical
line while travelling east ($r_x > 0$) is a hit on the **east** wall (`EA`),
travelling west on the **west** wall (`WE`); crossing a horizontal line while
travelling south ($r_y > 0$) is the **south** wall (`SO`), travelling north
the **north** wall (`NO`). In other words a wall is named after the direction
you look in to see it: a player spawned facing north sees the `NO` texture
straight ahead.

Where along the wall the ray hit decides the texture column. `wall_pos` is the
fractional part of $h_y$ for a vertical line and of $h_x$ for a horizontal
one, and `tex_x = wall_pos * tex.w`. On the west and south walls `tex_x` is
mirrored (`tex.w - tex_x - 1`): standing in a room, the east wall runs
north→south from your left to your right, but the west wall runs
south→north, so without the mirror the same texture would appear flipped on
opposite walls. With it, every texture reads left-to-right from where the
player stands.

Vertically, the texture is sampled with a step of `tex.h / line_height` per
screen pixel (`init_texcol`). When the wall is taller than the window, the
starting texture row is advanced by the clipped amount, so a close wall is
cropped rather than squashed.

### A note on the projection

Because $\varphi$ is linear in the column index, the columns are spaced
evenly in *angle*, while a pinhole camera spaces them evenly on a flat image
plane (screen position proportional to $\tan(\varphi - \theta)$). At a 60°
field of view the two differ by a few percent near the screen edges, so a
long straight wall bends very slightly there. The classic alternative is the
camera-plane formulation from Lode's tutorial,
$\mathbf{r} = \mathbf{d} + c\,\mathbf{plane}$ with $c \in [-1, 1]$, which is
planar by construction; we kept the angular form for its simplicity.

### Where to look

| What | File |
|---|---|
| Spawn position and angle | `srcs/parse/init_player.c` |
| Keys, turning | `srcs/mlx/hooks.c` |
| Moving, sliding along walls | `srcs/mlx/move_player.c` |
| Ray angles, fisheye correction, wall height | `srcs/mlx/raycast.c` |
| Grid walk (DDA) | `srcs/mlx/dda.c` |
| Texture choice and texture column | `srcs/texture_utils.c` |
| Drawing one textured column | `srcs/mlx/draw_texture.c` |
| Floor, ceiling, frame loop | `srcs/mlx/render.c` |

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
