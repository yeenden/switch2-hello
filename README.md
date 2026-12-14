# switch2-hello dev branch

This is the development branch for testing without the risk of pushing bad code into the main branch for finished product/code.

## Lichii

Open `build/lichii/switch2_hello_lichii.nro` in Lichii. This build draws the
rainbow wave with the Switch 1 libnx framebuffer. Press Plus to exit.
It does not exercise NX2 graphics services or OpenGL ES.

With a standard devkitPro Switch installation including libnx, run

```sh
cmake -S . -B build/lichii -DCMAKE_TOOLCHAIN_FILE="$DEVKITPRO/cmake/Switch.cmake"
cmake --build build/lichii
```

The tested libnx revision was 846b36ed45ee65afaafc683edc77cb115b58c689.
Include LICENSE-libnx.txt when distributing the compatibility build.

## NX2 OpenGL ES

Use the libounce toolchain in a separate build directory.

```sh
cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE="$DEVKITPRO/libounce/cmake/Switch2.cmake"
cmake --build build
```

This produces `build/switch2_hello.nro` for NX2 graphics testing.

## Bouncing icon

Both targets require Python 3 and Pillow on the build host. The build embeds
`assets/icon-256.png` (256×256 RGB) in the NRO. No runtime asset folder is
needed. The 128-pixel icon moves automatically and pulses by 5 pixels in either
direction. Each letter has its own collision rectangle. A struck letter
scatters, rejoins the wave after 1.55 seconds and becomes solid again once
clear of the icon. Press Plus to exit.
