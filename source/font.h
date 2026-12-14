#pragma once

#define MESSAGE "HELLO SWITCH 2!"

// Five-by-seven bitmap font.
static const unsigned char font[][7] = {
    // H
    {17,17,17,31,17,17,17},
    // E
    {31,16,16,30,16,16,31},
    // L
    {16,16,16,16,16,16,31},
    // O
    {14,17,17,17,17,17,14},
    // W
    {17,17,17,21,21,21,10},
    // R
    {30,17,17,30,20,18,17},
    // D
    {30,17,17,17,17,17,30},
    // !
    {4,4,4,4,4,0,4},
    // S, I, T, C, 2
    {15,16,16,14,1,1,30},
    {31,4,4,4,4,4,31},
    {31,4,4,4,4,4,4},
    {15,16,16,16,16,16,15},
    {14,17,1,2,4,8,31}
};

static int glyph_index(char c)
{
    switch (c) {
        case 'H': return 0;
        case 'E': return 1;
        case 'L': return 2;
        case 'O': return 3;
        case 'W': return 4;
        case 'R': return 5;
        case 'D': return 6;
        case '!': return 7;
        case 'S': return 8;
        case 'I': return 9;
        case 'T': return 10;
        case 'C': return 11;
        case '2': return 12;
        default: return -1;
    }
}
