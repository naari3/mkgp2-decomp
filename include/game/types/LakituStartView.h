#ifndef GAME_TYPES_LAKITUSTARTVIEW_H
#define GAME_TYPES_LAKITUSTARTVIEW_H

/* The start-countdown Lakitu (0x58 bytes) as the C helpers see it; the C++
 * class is in game/LakituStartPrivate.h. */
typedef struct LakituStartView {
    int phase;              /* 0x00 */
    float frame;            /* 0x04 */
    float released;         /* 0x08 */
    float ground;           /* 0x0C */
    float angle;            /* 0x10 */
    float matrix[3][4];     /* 0x14 */
    void *model;            /* 0x44: clNormal3D */
    float x, y, z;          /* 0x48 */
    int holdFrames;         /* 0x54 */
} LakituStartView;

#endif /* GAME_TYPES_LAKITUSTARTVIEW_H */
