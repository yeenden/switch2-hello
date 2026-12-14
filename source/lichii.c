#include <math.h>
#include <switch.h>
#include "font.h"

_Static_assert(sizeof(MESSAGE)-1 <= 17, "Message exceeds framebuffer width");

static u32 rainbow(float h)
{
    h = (h - floorf(h)) * 6;
    u32 a = (u32)((h - floorf(h)) * 255), b = 255 - a;
    u32 colors[] = {RGBA8_MAXALPHA(255,a,0), RGBA8_MAXALPHA(b,255,0),
                    RGBA8_MAXALPHA(0,255,a), RGBA8_MAXALPHA(0,b,255),
                    RGBA8_MAXALPHA(a,0,255), RGBA8_MAXALPHA(255,0,b)};
    return colors[(int)h % 6];
}

static void draw(u32 *pixels, u32 pitch, float t)
{
    for (int y=0; y<720; y++)
        for (int x=0; x<1280; x++)
            pixels[y*pitch+x] = RGBA8_MAXALPHA(6,4,14);

    const int length = sizeof(MESSAGE)-1;
    for (int i=0; i<length; i++) {
        int g = glyph_index(MESSAGE[i]);
        if (g < 0) continue;
        int left = (1280-(6*length-1)*12)/2 + i*72;
        int top = 318 - (int)(50*sinf((left+30-640)*0.009817477f-t*3.14159265f));
        for (int col=0; col<5; col++) {
            int x = left + col*12;
            u32 color = rainbow(x/1068.0f-t*0.2f);
            for (int row=0; row<7; row++) {
                if (!(font[g][row] & (16>>col))) continue;
                for (int y=0; y<10; y++)
                    for (int dx=0; dx<10; dx++)
                        pixels[(top+row*12+y)*pitch+x+dx] = color;
            }
        }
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
        draw(pixels,stride/4,(ns%10000000000ULL)*1e-9f);
        framebufferEnd(&fb);
    }
    framebufferClose(&fb);
    return 0;
}
