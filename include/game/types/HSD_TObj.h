#ifndef GAME_TYPES_HSD_TOBJ_H
#define GAME_TYPES_HSD_TOBJ_H

/* sysdolphin's texture object; members and offsets as in doldecomp/melee's
 * baselib/tobj.h (libs/melee), with plain types for the GX enums. */
typedef struct HSD_TObj HSD_TObj;
struct HSD_TObj {
    /* 0x00 */ void *class_info;
    /* 0x04 */ unsigned short ref_count;
    /* 0x06 */ unsigned short ref_count_individual;
    /* 0x08 */ struct HSD_TObj *next;
    /* 0x0C */ int id;           /* GXTexMapID */
    /* 0x10 */ int src;          /* GXTexGenSrc */
    /* 0x14 */ unsigned int mtxid;
    /* 0x18 */ float rotate[4];  /* quaternion */
    /* 0x28 */ float scale[3];
    /* 0x34 */ float translate[3];
    /* 0x40 */ int wrap_s;       /* GXTexWrapMode */
    /* 0x44 */ int wrap_t;
    /* 0x48 */ unsigned char repeat_s;
    /* 0x49 */ unsigned char repeat_t;
    /* 0x4A */ unsigned short desc_id;
    /* 0x4C */ unsigned int flags; /* TEX_COORD_MASK: texture coordinate source */
    /* 0x50 */ float blending;
    /* 0x54 */ int magFilt;      /* GXTexFilter */
    /* 0x58 */ void *imagedesc;  /* HSD_ImageDesc */
    /* 0x5C */ void *tlut;
    /* 0x60 */ void *lod;
    /* 0x64 */ void *aobj;
    /* 0x68 */ void **imagetbl;
    /* 0x6C */ void **tluttbl;
    /* 0x70 */ unsigned char tlut_no;
    /* 0x74 */ float mtx[3][4];
    /* 0xA4 */ int coord;        /* GXTexCoordID */
    /* 0xA8 */ void *tev;        /* HSD_TObjTev */
};

/* HSD_TObj::flags & TEX_COORD_MASK: where the texture coordinates come from. */
#define TEX_COORD_UV 0
#define TEX_COORD_REFLECTION 1
#define TEX_COORD_HILIGHT 2
#define TEX_COORD_MASK 0xF

#endif /* GAME_TYPES_HSD_TOBJ_H */
