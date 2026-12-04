#ifndef GAME_TYPES_BOOTCOLOR_H
#define GAME_TYPES_BOOTCOLOR_H

/* The frame clear colour (g_frameClearColor). BootDispatcher copies it
 * member by member, so the type has a written operator= (an implicit one
 * makes the compiler queue the function that copies it and emit it late). */
typedef struct BootColor {
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char a;
#ifdef __cplusplus
    BootColor &operator=(const BootColor &o)
    {
        r = o.r;
        g = o.g;
        b = o.b;
        a = o.a;
        return *this;
    }
#endif
} BootColor;

#endif /* GAME_TYPES_BOOTCOLOR_H */
