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
