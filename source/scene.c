#include "scene.h"
#include "font.h"
#include <math.h>
#include <stdbool.h>

enum { LENGTH = sizeof(MESSAGE)-1, HZ = 120 };
_Static_assert(LENGTH <= 17, "Message exceeds framebuffer width");

typedef struct {
    float x, y, age, dx, dy;
    bool scattered;
} Letter;

static Letter letters[LENGTH];
static Scene scene;
static float cx = 168, cy = 136, vx = 310, vy = 215;
static uint64_t tick;

static float clamp(float v, float lo, float hi)
{
    return fminf(hi, fmaxf(lo, v));
}

static void wall(float *pos, float *speed, float r, float extent)
{
    if (*pos < r) {
        *pos = r;
        *speed = fabsf(*speed);
    } else if (*pos > extent-r) {
        *pos = extent-r;
        *speed = -fabsf(*speed);
    }
}

static void step(void)
{
    const float dt = 1.0f/HZ;
    scene.time = (tick % (10*HZ))*dt;
    float r = ICON_SIZE * 0.5f + ICON_PULSE * 0.5f * sinf(3.14159265f*scene.time);
    cx += vx*dt;
    cy += vy*dt;
    wall(&cx, &vx, r, WIDTH);
    wall(&cy, &vy, r, HEIGHT);

    // Resolve one reflection per step, even if the icon hits several letters.
    float best = 1e6f, nx = 0, ny = 0;
    for (int i = 0; i < LENGTH; ++i) {
        if (glyph_index(MESSAGE[i]) < 0) continue;
        Letter *l = &letters[i];
        float x = (WIDTH-(6*LENGTH-1)*12)/2 + 72*i;
        float y = 318 - 50*sinf((x+30-640)*0.009817477f-scene.time*3.14159265f);
        if (l->scattered) {
            l->age += dt;
            // Fast outward kick followed by a smooth return to the moving wave.
            float u = clamp(l->age/1.55f, 0, 1);
            float kick = 6.75f*u*(1-u)*(1-u);
            x += kick*l->dx;
            y += kick*l->dy;
        }
        l->x = clamp(x, 0, WIDTH-58);
        l->y = clamp(y, 0, HEIGHT-82);
        // The exclamation mark only uses the middle bitmap column.
        float inset = MESSAGE[i]=='!' ? 24 : 0;
        float dx = cx-(l->x+29), dy = cy-(l->y+41);
        float px = r+29-inset-fabsf(dx), py = r+41-fabsf(dy);
        if (px <= 0 || py <= 0) {
            if (l->age >= 1.55f) l->scattered = false;
            continue;
        }
        if (l->scattered) continue;
        l->scattered = true;
        l->age = 0;
        l->dx = clamp(-dx*1.25f + ((i*73)%131)-65, -200, 200);
        l->dy = copysignf(135 + (i*37)%85, -dy);
        if (px < py && dx*vx < 0 && px < best) {
            best = px;
            nx = copysignf(1, dx);
            ny = 0;
        } else if (py <= px && dy*vy < 0 && py < best) {
            best = py;
            ny = copysignf(1, dy);
            nx = 0;
        }
    }
    if (nx) { vx = -vx; cx += nx*best; }
    if (ny) { vy = -vy; cy += ny*best; }
    wall(&cx, &vx, r, WIDTH);
    wall(&cy, &vy, r, HEIGHT);
    scene.size = lroundf(2*r);
    scene.x = (int)clamp(roundf(cx-r), 0, WIDTH-scene.size);
    scene.y = (int)clamp(roundf(cy-r), 0, HEIGHT-scene.size);
}

const Scene *scene_update(uint64_t elapsed_ns)
{
    uint64_t target = elapsed_ns/1000000000*HZ + elapsed_ns%1000000000*HZ/1000000000;
    if (target > tick+HZ) tick = target-HZ; // Avoid replaying a long suspend.
    while (tick <= target) {
        step();
        tick++;
    }
    scene.count = 0;
    for (int i = 0; i < LENGTH; ++i) {
        int g = glyph_index(MESSAGE[i]);
        if (g < 0) continue;
        for (int row = 0; row < 7; row++)
            for (int col = 0; col < 5; col++)
                if (font[g][row] & (16>>col))
                    scene.blocks[scene.count++] = (Block){
                        lroundf(letters[i].x)+12*col, lroundf(letters[i].y)+12*row};
    }
    return &scene;
}
