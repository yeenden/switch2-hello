#pragma once
#include <stdint.h>

enum { ICON_SIZE = 128, ICON_PULSE = 5 };
enum { WIDTH = 1280, HEIGHT = 720, MAX_BLOCKS = 17 * 35 };
typedef struct { int x, y; } Block;
typedef struct {
    Block blocks[MAX_BLOCKS];
    int count, x, y, size;
    float time;
} Scene;

extern const unsigned char icon[256*256*4];
const Scene *scene_update(uint64_t elapsed_ns);
