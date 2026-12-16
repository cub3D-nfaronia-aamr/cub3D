*This project has been created as part of the 42 curriculum by nfaronia , aamr.*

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
make        # build ./cub3d (also builds libft and MiniLibX)
make clean  # remove object files
make fclean # remove object files and the binary
make re     # rebuild everything
```

### 💻 Execution

```bash
cd test
../cub3d test.cub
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

AI assistance was used to :
- help find study resources
- understand algorithms
- clarify edge cases.
- Organize and structure the README.
- Refine descriptions and instructions.
- Review the code against the subject and the Norm before submission.
