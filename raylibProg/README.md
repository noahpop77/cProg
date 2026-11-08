# raylibProg

A minimal C program built on [raylib](https://www.raylib.com/). It opens an
800×450 window, fills it with a solid light-gray background, and keeps it open
until the user closes it. There is no gameplay, no input handling beyond the
close request, no asset loading, and no audio.

This document describes exactly what the program does, what it depends on, how
it is built and linked, and what is required to run or redistribute it.

---

## What the program does

The entire program is `main.c`:

Step by step:

1. **`InitWindow(800, 450, "raylib - hello window")`**
   Creates an 800×450 window titled `raylib - hello window`, creates an
   OpenGL 3.3 context, and initializes raylib's internal graphics layer
   (`rlgl`). If this fails (for example, no display is available), raylib
   reports the error and the program exits.

2. **`SetTargetFPS(60)`**
   Tells raylib to cap the main loop at approximately 60 iterations per
   second. Without this, the loop would spin as fast as the CPU/GPU allow and
   waste power. The actual frame pacing is performed inside `EndDrawing()`.

3. **`while (!WindowShouldClose())`**
   The main loop. `WindowShouldClose()` returns `true` when the window's close
   button is pressed or the `Esc` key is pressed (raylib's default exit key).
   While it returns `false`, the loop body runs once per frame.

4. **`BeginDrawing()`**
   Marks the start of a frame. It sets up the render state and binds the
   back buffer that will be drawn into.

5. **`ClearBackground(RAYWHITE)`**
   Clears the whole back buffer to `RAYWHITE`, which raylib defines as
   `(245, 245, 245, 255)` — a near-white light gray. Because nothing else is
   drawn, this is the only visible content of the window.

6. **`EndDrawing()`**
   Marks the end of the frame. It swaps the back buffer to the screen (double
   buffering), polls input events, and applies the frame-rate cap configured
   by `SetTargetFPS()`. This is why the window updates smoothly instead of
   flickering.

7. **`CloseWindow()`**
   Destroys the window and releases the graphics context after the loop exits.

8. **`return 0`**
   Reports a successful exit to the shell.

## Project layout

```
raylibProg/
├── main.c                 # the program source
├── Makefile               # build rules and link flags
├── compile_flags.txt      # flags for clangd (editor), not used by make
├── hello                  # build output (created by `make`)
└── vendor/
    └── raylib-6.2/
        ├── LICENSE        # raylib license
        └── src/
            ├── raylib.h   # public header included by main.c
            ├── ...        # raylib source
            └── libraylib.a# prebuilt static raylib library
```

The `hello` binary is generated; everything else is source or prebuilt
dependency.

---

## Dependencies

### Build-time dependencies

| Dependency | Purpose |
|---|---|
| A C compiler (`cc`/`gcc`) | Compiles `main.c` and links the binary |
| `make` | Runs the build described in the `Makefile` |
| `raylib.h` + `libraylib.a` | Vendored in `vendor/raylib-6.2/` (version 6.2) |
| X11 development headers (`libx11`, `libxrandr`, `libxi`, `libxcursor`, `libxinerama`) | Required to link the X11/GLFW backend |
| OpenGL headers and libraries (`mesa`) | Required to link against `libGL` |

On Arch Linux these are provided by:

```bash
sudo pacman -S base-devel mesa libx11 libxrandr libxi libxcursor libxinerama
```

The raylib library was built from source with:

```bash
make PLATFORM=PLATFORM_DESKTOP
```

which selects the GLFW desktop backend, the X11 windowing backend, and the
OpenGL 3.3 graphics API (`GRAPHICS_API_OPENGL_33`).

### Runtime dependencies

The executable is **statically linked against raylib**, but it still uses the
system's shared libraries and GPU driver. `ldd ./hello` shows:

```
libGL.so.1  libGLdispatch.so.0  libGLX.so.0
libX11.so.6  libXrandr.so.2  libXi.so.6  libXcursor.so.1  libXinerama.so.1
libxcb.so.1  libXau.so.6  libXdmcp.so.6  libXext.so.6  libXfixes.so.3  libXrender.so.1
libm.so.6  libc.so.6
```

What that means in practice:

- **No `libraylib.so` is required.** raylib is compiled into the executable.
- **An X11 display is required**, either a native X11 session or XWayland on a
  Wayland session. The binary is built with the GLFW X11 backend, so a pure
  Wayland session without XWayland will not work.
- **An OpenGL 3.3-capable GPU driver is required** (Mesa for AMD/Intel,
  NVIDIA's proprietary driver, etc.). `libGL` is a loader that selects and
  loads the actual vendor driver at runtime, so this part cannot be bundled
  into the executable.
- The X11 and C libraries above are present on essentially every desktop
  Linux installation.

The binary is therefore portable across Linux desktops that meet those
conditions, without installing raylib itself.

---

## Building

From the project directory:

```bash
cd {repo path}/raylibProg
make
```

This produces `./hello`.

To remove the build output:

```bash
make clean
```

`make clean` deletes only the `hello` binary. It does not touch `vendor/`.

### What the Makefile does

```make
CC       ?= cc
CFLAGS   ?= -std=c11 -Wall -Wextra -O2

RAYLIB   := vendor/raylib-6.2
CPPFLAGS := -I$(RAYLIB)/src
LDLIBS   := $(RAYLIB)/src/libraylib.a -lGL -lm -lpthread -ldl -lrt \
            -lX11 -lXrandr -lXi -lXcursor -lXinerama

hello: main.c
	$(CC) $(CFLAGS) $(CPPFLAGS) -o $@ $< $(LDLIBS)
```

- `-std=c11` — compile as ISO C11.
- `-Wall -Wextra` — enable standard warnings.
- `-O2` — optimize.
- `-Ivendor/raylib-6.2/src` — find `raylib.h`.
- `vendor/raylib-6.2/src/libraylib.a` — link raylib statically.
- `-lGL -lm -lpthread -ldl -lrt` — OpenGL, math, threading, dynamic loading,
  and real-time libraries used by raylib.
- `-lX11 -lXrandr -lXi -lXcursor -lXinerama` — X11 libraries used by GLFW.

---

## Running

```bash
./hello
```

Close the window with the window manager's close button or by pressing `Esc`.

---

## Rebuilding the raylib static library

`vendor/raylib-6.2/src/libraylib.a` is already built and checked in. If you
change raylib's source, upgrade it, or delete the archive, rebuild it with:

```bash
cd vendor/raylib-6.2/src
make PLATFORM=PLATFORM_DESKTOP
```

This regenerates `libraylib.a` in the same directory. The build requires the
X11 and OpenGL development headers listed above.

---

## Editor / language-server support

`compile_flags.txt` contains:

```
-std=c11
-Ivendor/raylib-6.2/src
```

This file is read by `clangd` (the C language server used by Neovim and other
editors), **not** by `make` or the compiler. It tells `clangd` the same
include path the `Makefile` gives the compiler, so the editor can resolve
`raylib.h` and avoid false "undeclared function" diagnostics.

Relative paths in `compile_flags.txt` are resolved from the directory
containing the file. If the build flags change, update both the `Makefile` and
this file to keep the editor and the build in agreement.

---

## Customizing

All behavior lives in `main.c`:

- **Window size** — change `screenWidth` and `screenHeight`.
- **Window title** — change the third argument to `InitWindow`.
- **Background color** — replace `RAYWHITE` in `ClearBackground` with another
  raylib color (for example `BLACK`, `DARKBLUE`, or a custom `Color`).
- **Frame rate** — change the argument to `SetTargetFPS`.

Adding drawing calls between `BeginDrawing()` and `EndDrawing()` is what turns
this into a graphical program; anything drawn is discarded at the next
`ClearBackground()`.

---

## Third-party software

- **raylib 6.2** — Copyright (c) 2013-2026 Ramon Santamaria (@raysan5).
  Distributed under the zlib/libpng license. See
  `vendor/raylib-6.2/LICENSE`.
- **GLFW** — bundled inside raylib's source tree, used as the windowing/input
  backend.

---

## Troubleshooting

| Symptom | Cause / fix |
|---|---|
| `raylib.h: No such file or directory` | `vendor/` is missing or `libraylib.a` was removed; rebuild raylib as shown above. |
| Link errors mentioning `Xrandr`, `Xi`, `Xcursor`, `Xinerama`, or `GL` | Install the corresponding X11/OpenGL development packages. |
| `Failed to initialize GLFW` / no display | No X11 display available. Ensure `DISPLAY` is set, or run under XWayland. |
| Editor shows `Call to undeclared function ...` | `compile_flags.txt` is missing or its include path is wrong; restart the language server after fixing it. |
| Window opens but is blank white | Expected — the program only clears the background to `RAYWHITE` and draws nothing else. |
