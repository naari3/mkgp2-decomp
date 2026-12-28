#ifndef GAME_TYPES_MOBJVIEW_H
#define GAME_TYPES_MOBJVIEW_H

/* An HSD_MObj with the one extra word this game's MObj subclasses add at
 * 0x20 (instance size 0x24): AdjustColorMObj keeps its TEV constant colour
 * there, the model MObj class (MObj_InitMember) the rgba of the MJObj it
 * was loaded for. */
typedef struct MObjView {
    /* 0x00 */ unsigned char pad00[4];
    /* 0x04 */ unsigned int rendermode;
    /* 0x08 */ unsigned char pad08[0x18];
    /* 0x20 */ union {
        unsigned char color[4];
        unsigned char *owner; /* MJObj::rgba of the loading model */
    } ext;
} MObjView;

#endif /* GAME_TYPES_MOBJVIEW_H */
