#ifndef GAME_TYPES_TDRAWENTRY_H
#define GAME_TYPES_TDRAWENTRY_H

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

/* five-word vector attachment block: {head, x, y, z, tail} */
typedef struct TDrawVecBlk {
    unsigned int head;  /* 0x00 */
    float x;            /* 0x04 */
    float y;            /* 0x08 */
    float z;            /* 0x0C */
    unsigned int tail;  /* 0x10 */
} TDrawVecBlk;

/* registered entry: new TDrawEntry allocates 0x84 bytes; the members
 * past 0x6C are not accessed by name */
typedef struct TDrawEntry {
    TDrawObj *handle;     /* 0x00 (result of HSD_LObjLoadDesc) */
    /* params block passed to HSD_LObjLoadDesc starts here (0x04) */
    void *p04;            /* 0x04 */
    void *p08;            /* 0x08 */
    unsigned short mode;  /* 0x0C */
    unsigned short p0E;   /* 0x0E */
    unsigned char r;      /* 0x10 */
    unsigned char g;      /* 0x11 */
    unsigned char b;      /* 0x12 */
    unsigned char a;      /* 0x13 */
    TDrawVecBlk *vecA;    /* 0x14 -> &blkA or 0 */
    TDrawVecBlk *vecB;    /* 0x18 -> &blkB or 0 */
    void *variant;        /* 0x1C -> one of the case blocks below or 0 */
    TDrawVecBlk blkA;     /* 0x20..0x30 */
    TDrawVecBlk blkB;     /* 0x34..0x44 */
    float c1_value;       /* 0x48 (mode&3 == 1) */
    float c2_f0;          /* 0x4C (mode&3 == 2) */
    float c2_f1;          /* 0x50 */
    unsigned int c2_u2;   /* 0x54 */
    float c3_f0;          /* 0x58 (mode&3 == 3) */
    unsigned int c3_u1;   /* 0x5C */
    float c3_f2;          /* 0x60 */
    float c3_f3;          /* 0x64 */
    unsigned int c3_u4;   /* 0x68 */
    unsigned char pad_6C[0x18];
#ifdef __cplusplus
    TDrawEntry(); /* TransparentDraw.cpp; linked as TransparentDraw_ResetEntry */
#endif
} TDrawEntry;

#endif /* GAME_TYPES_TDRAWENTRY_H */
