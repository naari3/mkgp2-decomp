#ifndef GAME_TYPES_TDRAWENTRY_H
#define GAME_TYPES_TDRAWENTRY_H

#include "game/types/hsd_desc.h"

/* draw object: vtable + refcount + intrusive draw chain + position block */
typedef struct TDrawObjVtbl TDrawObjVtbl;

typedef struct TDrawPos {
    unsigned char pad0[0xC];
    float x;    /* 0x0C */
    float y;    /* 0x10 */
    float z;    /* 0x14 */
} TDrawPos;

typedef struct TDrawObj {
    TDrawObjVtbl *vt;         /* 0x00 */
    unsigned short refcount;  /* 0x04 */
    unsigned char pad6[6];
    struct TDrawObj *next;    /* 0x0C */
    unsigned char pad10[8];
    TDrawPos *pos;            /* 0x18 */
} TDrawObj;

struct TDrawObjVtbl {
    unsigned char pad0[0x30];
    void (*fn30)(TDrawObj *); /* 0x30 */
    void (*fn34)(TDrawObj *); /* 0x34 */
};

/* registered entry: new TDrawEntry allocates 0x84 bytes. It keeps its own
 * copy of a scene light description and of everything the description points
 * at, and hands the copy to HSD_LObjLoadDesc; the members past 0x6C are not
 * accessed by name */
typedef struct TDrawEntry {
    TDrawObj *handle;                /* 0x00 (result of HSD_LObjLoadDesc) */
    BuiltinLightDesc desc;           /* 0x04 */
    BuiltinWObjDesc position;        /* 0x20, desc.position -> here or 0 */
    BuiltinWObjDesc interest;        /* 0x34, desc.interest -> here or 0 */
    float shininess;                 /* 0x48, desc.u of an infinite light */
    BuiltinLightPointDesc point;     /* 0x4C, desc.u of a point light */
    BuiltinLightSpotDesc spot;       /* 0x58, desc.u of a spot light */
    unsigned char pad_6C[0x18];
#ifdef __cplusplus
    TDrawEntry(); /* TransparentDraw.cpp; linked as TransparentDraw_ResetEntry */
#endif
} TDrawEntry;

#endif /* GAME_TYPES_TDRAWENTRY_H */
