#ifndef GAME_TYPES_HSD_MOBJ_H
#define GAME_TYPES_HSD_MOBJ_H

/* sysdolphin's material object as the game units see it. Member names and
 * offsets are those of doldecomp/melee's baselib/mobj.h (libs/melee); the
 * game's subclasses add one word at 0x20 (game/types/MObjView.h). */
typedef struct HSD_MObj HSD_MObj;

/* The pixel engine settings of a material (melee's HSD_PEDesc, 0xC bytes;
 * state.c's HSD_SetupPEMode reads them). */
struct HSD_PEDesc {
    /* 0x0 */ unsigned char flags;
    /* 0x1 */ unsigned char ref0;
    /* 0x2 */ unsigned char ref1;
    /* 0x3 */ unsigned char dst_alpha;
    /* 0x4 */ unsigned char type;       /* GXBlendMode */
    /* 0x5 */ unsigned char src_factor; /* GXBlendFactor */
    /* 0x6 */ unsigned char dst_factor;
    /* 0x7 */ unsigned char logic_op;   /* GXLogicOp */
    /* 0x8 */ unsigned char z_comp;     /* GXCompare */
    /* 0x9 */ unsigned char alpha_comp0;
    /* 0xA */ unsigned char alpha_op;   /* GXAlphaOp */
    /* 0xB */ unsigned char alpha_comp1;
};

/* The class record, as far as game code reads it: only the unset hook
 * (melee's HSD_MObjInfo, +0x50). */
struct HSD_MObjInfo {
    /* 0x00 */ unsigned char parent[0x50]; /* HSD_ClassInfo and setup .. update */
    /* 0x50 */ void (*unset)(HSD_MObj *mobj, unsigned int rendermode);
};

struct HSD_MObj {
    /* 0x00 */ HSD_MObjInfo *class_info;
    /* 0x04 */ unsigned int rendermode;
    /* 0x08 */ void *tobj;    /* HSD_TObj */
    /* 0x0C */ void *mat;     /* HSD_Material */
    /* 0x10 */ HSD_PEDesc *pe; /* MObj_SetPEDesc copies one in */
    /* 0x14 */ void *aobj;    /* HSD_AObj */
    /* 0x18 */ void *tevdesc; /* HSD_TExpTevDesc */
    /* 0x1C */ void *texp;    /* HSD_TExp; GXChannel_PushChannelColors reads its constant */
};

#endif /* GAME_TYPES_HSD_MOBJ_H */
