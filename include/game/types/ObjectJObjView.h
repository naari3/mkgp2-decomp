#ifndef GAME_TYPES_OBJECTJOBJVIEW_H
#define GAME_TYPES_OBJECTJOBJVIEW_H

struct HSD_JObj;

/* The clNormal3D model object (0x5C bytes) as the C helpers see it.
 * Merged from 4 per-TU views by tools/struct_merge.py: members are
 * the ones some TU accesses; the size is the largest any view declared. */
typedef struct ObjectJObjView ObjectJObjView;
struct ObjectJObjView {
    /* 0x000 */ unsigned char pad_000[0x2];
    /* 0x002 */ unsigned char dirty;
    /* 0x003 */ unsigned char pad_003[0x5];
    /* 0x008 */ float frame;
    /* 0x00C */ unsigned char pad_00C[0x8];
    /* 0x014 */ float end_frame;
    /* 0x018 */ void *override;
    /* 0x01C */ unsigned char pad_01C[0x8];
    /* 0x024 */ void *archive;   /* the loaded archive (Archive_GetCurrent) */
    /* 0x028 */ unsigned char pad_028[0x4];
    /* 0x02C */ struct HSD_JObj *jobj;  /* root joint */
    /* 0x030 */ unsigned char pad_030[0x18];
    /* 0x048 */ unsigned char flag48;  /* clNormal3D::enabled (SetEnabled) */
    /* 0x049 */ unsigned char pad_049[0x13];
};

#endif /* GAME_TYPES_OBJECTJOBJVIEW_H */
