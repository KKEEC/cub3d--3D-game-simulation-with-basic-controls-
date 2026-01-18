# cub3d-Hive

Lightweight Wolf3D-style raycaster built for the 42/Hive Cub3D project. It uses MiniLibX on Linux, parses `.cub` map files, and renders textured walls with a simple image buffer to avoid flicker.

## Requirements
- Linux with X11 development headers
- `make`, `gcc`
- For MiniLibX: `libxext-dev libxrandr-dev libx11-dev libbsd-dev` (Debian/Ubuntu)

## Build
```bash
make
```

## Run
```bash
./cub3D maps/map1.cub
```

## Controls
- `W / S`: move forward / backward
- `A / D`: strafe left / right
- `Left / Right arrows`: rotate camera
- `Esc`: quit

## Map format (cub)
```
NO ./path/to/north.xpm
SO ./path/to/south.xpm
WE ./path/to/west.xpm
EA ./path/to/east.xpm
F  R,G,B   (floor color)
C  R,G,B   (ceiling color)

111111
1N0 11
111111
```
- Map must be closed by walls (`1`).
- Exactly one player start: `N`, `S`, `E`, or `W`.
- Only allowed chars in map: `0 1 N S E W` and spaces.

## Project layout
- `main.c` – argument parsing and bootstrap
- `srcs/` – parsing, validation, game init, raycasting/rendering, input handling
- `utils/` – string helpers, `get_next_line`, split/atoi, free helpers
- `minilibx-linux/` – bundled MiniLibX (built automatically by `make`)
- `maps/` – sample map(s)

## Troubleshooting
- Ensure X11 dev packages are installed before `make`.
- If textures fail to load, check paths in the `.cub` file and that files are 64x64 XPM.
- Use `make re` for a clean rebuild if you change MiniLibX or headers.
