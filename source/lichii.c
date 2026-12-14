#include <math.h>
#include <switch.h>
#include "scene.h"
#include <string.h>

static u32 rainbow(float h)
{
    h = (h - floorf(h)) * 6;
    u32 a = (u32)((h - floorf(h)) * 255), b = 255 - a;
    u32 colors[] = {RGBA8_MAXALPHA(255,a,0), RGBA8_MAXALPHA(b,255,0),
                    RGBA8_MAXALPHA(0,255,a), RGBA8_MAXALPHA(0,b,255),
                    RGBA8_MAXALPHA(a,0,255), RGBA8_MAXALPHA(255,0,b)};
    return colors[(int)h % 6];
}

static void draw(u32 *pixels, u32 pitch, const Scene *s)
{
    for (int y = 0; y < HEIGHT; y++)
        for (int x = 0; x < WIDTH; x++)
            pixels[y*pitch+x] = RGBA8_MAXALPHA(6,4,14);

    for (int i = 0; i < s->count; ++i) {
        Block b = s->blocks[i];
        u32 color = rainbow(b.x/1068.0f-s->time*0.2f);
        for (int y = 0; y < 10; y++)
            for (int x = 0; x < 10; x++)
                pixels[(b.y+y)*pitch+b.x+x] = color;
    }

    int column[ICON_SIZE + ICON_PULSE];
    for (int x = 0; x < s->size; x++)
        column[x] = (x*256+128)/s->size;
    for (int y = 0; y < s->size; y++) {
        u32 *dst = pixels + (s->y+y)*pitch + s->x;
        const unsigned char *row = icon + column[y]*256*4;
        for (int x = 0; x < s->size; x++)
            memcpy(dst+x, row+4*column[x], 4);
    }
}

int main(void)
{
    Framebuffer fb;
    if (R_FAILED(framebufferCreate(&fb,nwindowGetDefault(),1280,720,PIXEL_FORMAT_RGBA_8888,2)))
        return 1;
    if (R_FAILED(framebufferMakeLinear(&fb))) {
        framebufferClose(&fb);
        return 1;
    }
    padConfigureInput(1,HidNpadStyleSet_NpadStandard);
    PadState pad;
    padInitializeDefault(&pad);
    u64 start = armGetSystemTick();
    while (appletMainLoop()) {
        padUpdate(&pad);
        if (padGetButtonsDown(&pad) & HidNpadButton_Plus) break;
        u32 stride;
        u32 *pixels = framebufferBegin(&fb,&stride);
        if (!pixels) break;
        u64 ns = armTicksToNs(armGetSystemTick()-start);
        draw(pixels,stride/4,scene_update(ns));
        framebufferEnd(&fb);
    }
    framebufferClose(&fb);
    return 0;
}
