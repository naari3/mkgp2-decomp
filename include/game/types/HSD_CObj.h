#ifndef GAME_TYPES_HSD_COBJ_H
#define GAME_TYPES_HSD_COBJ_H

/* The head of a sysdolphin camera object (cobj.h), up to the members the
 * game reaches directly. Replacing view_mtx goes with setting 0x80000002
 * in flags (Scene3D's CObj_SetWorldMatrix). */
typedef struct HSD_CObj HSD_CObj;
struct HSD_CObj {
    /* 0x00 */ void *class_info;
    /* 0x04 */ unsigned char pad_04[0x4];
    /* 0x08 */ unsigned int flags;
    /* 0x0C */ unsigned char pad_0C[0x48];
    /* 0x54 */ float view_mtx[3][4];
};

#endif /* GAME_TYPES_HSD_COBJ_H */
