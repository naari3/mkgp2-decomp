#ifndef GAME_TYPES_LAKITUSTART_H
#define GAME_TYPES_LAKITUSTART_H

struct clNormal3D;

/* The start-countdown Lakitu (0x58 bytes): drops in with the start lights
 * and lifts off when the race starts. Constructor LakituStart_Init.cpp;
 * the C helpers see it as LakituStartView. */
struct LakituStart {
    int phase;              /* 0x00 */
    float frame;            /* 0x04 */
    float released;         /* 0x08 */
    float ground;           /* 0x0C */
    float angle;            /* 0x10 */
    float matrix[3][4];     /* 0x14 */
    clNormal3D *model;      /* 0x44 */
    float x, y, z;          /* 0x48 */
    int holdFrames;         /* 0x54 */
    LakituStart(const char *file, int start, float x, float y, float z);
#ifdef LAKITUSTART_DTOR
    ~LakituStart();
#endif
};

#endif /* GAME_TYPES_LAKITUSTART_H */
