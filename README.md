*This project has been created as part of the 42 curriculum by nfaronia, aamr.*

# cub3D

## 📝 Description

cub3D is a small first-person 3D maze renderer written in C with the MiniLibX
graphics library, inspired by early raycasting games.

The program reads a scene description file (`.cub`) that defines the four wall
textures, the floor and ceiling colours and a 2D map. It then draws a 3D view
of the maze from the player's point of view:

- one ray is cast per screen column with the **DDA** algorithm until it hits a wall;
- the **perpendicular** distance to the wall is used to compute the wall height
  (this avoids the fisheye effect);
- the wall slice is textured with the texture of the side that was hit
  (north, south, east or west), and the rest of the column is filled with the
  ceiling and floor colours.

---

## 📌 Instructions

### 🛠️ Compilation

Requires Linux with X11 (`libx11-dev`, `libxext-dev`) and `cc`.

```bash
make        # build ./cub3D (also builds libft and MiniLibX)
make clean  # remove object files
make fclean # remove object files and the binary
make re     # rebuild everything
```

### 💻 Execution

```bash
cd test
../cub3D test.cub
```

Texture paths in the `.cub` file are relative to the directory you run from.

| Key       | Action              |
|-----------|---------------------|
| `W` / `S` | move forward / back |
| `A` / `D` | strafe left / right |
| `←` / `→` | look left / right   |
| `ESC` or the window's close button | quit |

### 🗺️ The `.cub` file

```
NO ./textures/north.xpm
SO ./textures/south.xpm
WE ./textures/west.xpm
EA ./textures/east.xpm

F 220,100,0
C 0,100,220

111111
100001
10N001
111111
```

- `NO` `SO` `WE` `EA`: path to an `.xpm` texture for each wall side.
- `F` / `C`: floor / ceiling colour as `R,G,B` (0–255).
- Map: `1` wall, `0` floor, one of `N` `S` `E` `W` for the player's start
  position and direction, spaces for empty areas. The map must be the last element and
  must be closed by walls.

Any error in the file (missing or duplicate element, bad colour, unknown
character, open map, zero or several players, wrong extension...) prints
`Error` followed by a message and exits.

---

## 🧮 How the raycasting works

The world is the 2D grid from the `.cub` file. Each cell is 1 unit wide.
`x` grows to the right and `y` grows **down** (screen convention), so north is
`y - 1`. The 3D look comes from one simple idea: **for every column of the
window, cast one ray into the grid, find the first wall it hits, and draw that
wall taller when it is close and shorter when it is far.**

The code lives in `src/render/raycast.c` (rays), `src/render/texture.c`
(texture lookup) and `src/render/move.c` (movement).

### 1. Player and camera

The player is stored as:

```
pos   = (x, y)      position in the grid, e.g. (3.5, 2.5) = centre of cell (3, 2)
dir   = (xd, yd)    unit vector the player looks along
angle               the same direction as an angle: xd = cos(angle), yd = sin(angle)
```

| Start letter | `dir`     | `angle`  |
|--------------|-----------|----------|
| `N`          | (0, -1)   | -π/2     |
| `S`          | (0, 1)    | π/2      |
| `E`          | (1, 0)    | 0        |
| `W`          | (-1, 0)   | π        |

The **camera plane** is a short segment perpendicular to `dir`, pointing to the
player's right. Think of it as the screen placed in front of the player:

```
plane = (-yd, xd) * FOV_PLANE        FOV_PLANE = 0.66
```

The field of view is `2 * atan(0.66 / 1) ≈ 66°`.

```
              plane (left end)        plane (right end)
                    \_______________________/      <- the "screen"
                     \          |          /
                      \         | dir     /
                       \        |        /
                        \       |       /
                         \      |      /
                              player
```

### 2. One ray per screen column

For screen column `col` (0 … WIDTH-1) we compute where it lies on the camera
plane, from -1 (left edge) to +1 (right edge):

```
camera_x = 2 * col / WIDTH - 1
ray_dir  = dir + plane * camera_x
```

So `col = 0` looks along the left edge of the view, `col = 500` looks straight
ahead, and `col = 999` looks along the right edge.

### 3. DDA: walking the grid until a wall

A ray crosses vertical grid lines (`x = 1, 2, 3 …`) and horizontal grid lines
(`y = 1, 2, 3 …`). **DDA** (Digital Differential Analysis) jumps from one grid
line to the next, always taking the closer one, and checks the cell it enters.
It never misses a wall and never tests the same cell twice.

We need:

```
delta_x = |1 / ray_dir.x|     ray length to cross one full cell in x
delta_y = |1 / ray_dir.y|     ray length to cross one full cell in y
```

(If a component is 0 the delta is set to a huge number, `1e30`, so that axis
is never chosen.)

Then the distance from the player to the **first** grid line on each axis,
and the direction we step in:

```
if ray_dir.x < 0:  step_x = -1,  side_x = (pos.x - map_x)       * delta_x
else:              step_x = +1,  side_x = (map_x + 1 - pos.x)   * delta_x
(same for y)
```

`map_x, map_y` start as the cell the player stands in: `(int)pos.x, (int)pos.y`.

The loop:

```
while no wall:
    if side_x < side_y:            # next vertical line is closer
        side_x += delta_x
        map_x  += step_x
        side    = 0                # we crossed a vertical line (east/west face)
    else:                          # next horizontal line is closer
        side_y += delta_y
        map_y  += step_y
        side    = 1                # we crossed a horizontal line (north/south face)
    if map[map_y][map_x] != '0':  wall hit
```

### 4. Distance to the wall (and why there is no fisheye)

After the loop, `side_x` / `side_y` already point **one cell past** the wall,
so we take one delta back:

```
perp = side_x - delta_x     if side == 0
perp = side_y - delta_y     if side == 1
```

This is the **perpendicular** distance from the camera plane to the wall, not
the straight-line (Euclidean) distance from the player. Using the Euclidean
distance would make walls at the edges of the screen look smaller and give
a rounded "fisheye" picture. It works because `ray_dir` was **not**
normalised: its component along `dir` is always exactly 1, so the ray length
measured with `delta` is already the perpendicular distance.

### 5. Wall height on screen

```
height = HEIGHT / perp
start  = HEIGHT / 2 - height / 2
end    = HEIGHT / 2 + height / 2
```

A wall 1 unit away fills the whole window height. A wall 2 units away is half as tall.
The wall is centred on the horizon line `HEIGHT / 2`.

### 6. Texture: which image and which pixel of it

**Which texture** depends on the side that was hit and the ray direction
(`wall_texture()`):

| Hit                          | Wall face hit | Texture |
|------------------------------|---------------|---------|
| `side 0`, ray going east     | west face     | `WE`    |
| `side 0`, ray going west     | east face     | `EA`    |
| `side 1`, ray going south    | north face    | `NO`    |
| `side 1`, ray going north    | south face    | `SO`    |

**Texture column** (`tex_x`): where exactly along the wall the ray hit.

```
wall  = pos.y + perp * ray_dir.y    if side == 0
wall  = pos.x + perp * ray_dir.x    if side == 1
tex_x = (int)((wall - floor(wall)) * tex_width)
```

`wall - floor(wall)` is the fractional part (0 to 1) of the hit point along the
wall. For two of the four faces the texture is mirrored
(`tex_x = tex_width - tex_x - 1`) so that the images never look flipped.

**Texture row** (`tex_y`) for a screen pixel `y` inside the wall slice:

```
v     = (y - start) / height        0 at the top of the wall, 1 at the bottom
tex_y = (int)(v * tex_height)
color = texture pixel at (tex_x, tex_y)
```

### 7. Floor and ceiling

Every pixel of the column that is not part of the wall is filled with a flat
colour: the ceiling colour above the horizon, the floor colour below it.
An `R,G,B` colour from the `.cub` file is packed into one integer:

```
color = (R << 16) | (G << 8) | B
```

### 8. Writing a pixel into the image

All drawing goes into one MiniLibX image buffer, which is put on the window
once per frame. The address of pixel `(x, y)` inside the buffer is:

```
offset = y * size_line + x * (bits_per_pixel / 8)
```

`size_line` is the number of bytes in one image row (usually `WIDTH * 4`).

### 🔍 Worked example: computing one dot

Map `test/test.cub`, the player `N` is in cell (3, 2):

```
      x: 0 1 2 3 4 5
y = 0:   1 1 1 1 1 1
y = 1:   1 0 0 0 0 1
y = 2:   1 0 0 N 0 1
y = 3:   1 0 0 0 0 1
y = 4:   1 1 1 1 1 1
```

**Player:** `pos = (3.5, 2.5)`, facing north, so `dir = (0, -1)` and
`plane = (-(-1), 0) * 0.66 = (0.66, 0)`.

We compute the dot at **column 750, row 400** of the 1000×800 window.

**Ray direction**

```
camera_x = 2 * 750 / 1000 - 1     = 0.5
ray_dir  = (0, -1) + (0.66, 0) * 0.5
         = (0.33, -1)              slightly to the right of straight ahead
```

**DDA setup**

```
map      = (3, 2)
delta_x  = |1 / 0.33|  = 3.0303
delta_y  = |1 / -1|    = 1
step_x   = +1,  side_x = (3 + 1 - 3.5) * 3.0303 = 1.5152
step_y   = -1,  side_y = (2.5 - 2)     * 1      = 0.5
```

**DDA steps**

| Step | Compare           | Move              | Cell       | Content |
|------|-------------------|-------------------|------------|---------|
| 1    | 1.5152 < 0.5? no  | `side_y` → 1.5, y → 1 | (3, 1) | `0` keep going |
| 2    | 1.5152 < 1.5? no  | `side_y` → 2.5, y → 0 | (3, 0) | `1` **wall**, `side = 1` |

**Distance and height**

```
perp   = side_y - delta_y = 2.5 - 1 = 1.5
height = 800 / 1.5        = 533
start  = 400 - 266        = 134
end    = 400 + 266        = 666
```

Check: the wall face is the line `y = 1` and the player is at `y = 2.5`, so
the distance really is 1.5. ✔

**Texture** (64×64 images)

```
side 1, ray going north         -> SO texture
wall   = 3.5 + 1.5 * 0.33       = 3.995
tex_x  = (int)(0.995 * 64)      = 63  -> mirrored: 64 - 63 - 1 = 0
v      = (400 - 134) / 533      = 0.499
tex_y  = (int)(0.499 * 64)      = 31
```

So the dot at (750, 400) gets the colour of **pixel (0, 31) of the SO
texture**. It is written at byte offset `400 * 4000 + 750 * 4 = 1 603 000`
of the image buffer.

**Other dots in the same column**

- Row 50 is above `start` and above the horizon, so it is the **ceiling**:
  `C 0,100,220` gives `(0 << 16) | (100 << 8) | 220 = 0x0064DC`.
- Row 700 is below `end` and below the horizon, so it is the **floor**:
  `F 220,100,0` gives `0xDC6400`.

Doing this for all 1000 columns × 800 rows builds one frame.

### 9. Moving and turning

`MOVE_STEP = 0.2` units per key press, `ROT_STEP = 10°` (0.1745 rad).

```
W:  pos += dir * MOVE_STEP
S:  pos -= dir * MOVE_STEP
D:  pos += (-yd, xd) * MOVE_STEP     strafe right (same direction as the plane)
A:  pos -= (-yd, xd) * MOVE_STEP     strafe left
→:  angle += ROT_STEP,  dir = (cos(angle), sin(angle))
←:  angle -= ROT_STEP,  dir = (cos(angle), sin(angle))
```

**Collision:** the player is treated as a small square of half-size
`RADIUS = 0.15`. A move is allowed only if all four corners of that square
land on floor (`'0'`) cells. The x and y parts of the move are tested
separately, so when you walk into a wall at an angle you slide along it
instead of stopping.

---

## ✅ Features

- `.cub` parsing with full validation
- DDA raycasting without fisheye distortion
- Textured walls depending on the side hit
- Floor and ceiling colours
- Movement with wall collision (the player slides along walls)
- Minimap with the player and its view direction
- Clean exit with all memory freed

---

## 🗃️ Resources

### 📚 References
- [Lode's Computer Graphics Tutorial: Raycasting](https://lodev.org/cgtutor/raycasting.html)
- [MiniLibX documentation (42 Docs)](https://harm-smits.github.io/42docs/libs/minilibx)
- [DDA line drawing algorithm](https://en.wikipedia.org/wiki/Digital_differential_analyzer_(graphics_algorithm))

### 🤖 AI Usage

AI assistance was used for the following tasks:

- **Learning:** finding study resources and explaining the raycasting and DDA
  algorithms before we implemented them.
- **Parsing (`src/parse/`):** listing edge cases of the `.cub` format to test
  (bad colours, open maps, duplicate elements, wrong extension).
- **Review before submission:** checking the code against the subject and the
  Norm. This found the wrong key bindings, missing frees on exit, a minimap
  out-of-bounds read and norm errors, which were then fixed
  (`src/render/move.c`, `hook.c`, `utils.c`, `raycast.c`, `open_file.c`).
- **Build:** downloading MiniLibX from the Makefile.
- **README:** structuring this file and writing the raycasting explanation and
  its worked example, whose numbers were checked against the code.

All AI-generated content was reviewed, tested and is understood by both of us.
