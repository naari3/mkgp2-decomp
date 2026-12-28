#ifndef GAME_TYPES_HSD_COBJ_H
#define GAME_TYPES_HSD_COBJ_H

/* sysdolphin's camera object; members and offsets as in doldecomp/melee's
 * baselib/cobj.h (libs/melee). The game reaches only flags and view_mtx
 * directly: replacing view_mtx goes with setting 0x80000002 in flags
 * (clCamera::SetViewMatrix). */
typedef struct HSD_CObj HSD_CObj;
struct HSD_CObj {
    /* 0x00 */ void *class_info;
    /* 0x04 */ unsigned short ref_count;
    /* 0x06 */ unsigned short ref_count_individual;
    /* 0x08 */ unsigned int flags;
    /* 0x0C */ float viewport[4];          /* left, right, top, bottom */
    /* 0x1C */ unsigned short scissor[4];  /* left, right, top, bottom */
    /* 0x24 */ void *eyepos;               /* HSD_WObj */
    /* 0x28 */ void *interest;             /* HSD_WObj */
    /* 0x2C */ float up[3];                /* or the roll in up[0] */
    /* 0x38 */ float near_;                /* melee: near (a macro in Windows headers) */
    /* 0x3C */ float far_;                 /* melee: far */
    /* 0x40 */ float projection_param[4];  /* perspective fov, aspect; frustum / ortho top, bottom, left, right */
    /* 0x50 */ unsigned char projection_type;
    /* 0x54 */ float view_mtx[3][4];
    /* 0x84 */ void *aobj;                 /* HSD_AObj */
    /* 0x88 */ float (*proj_mtx)[4];
};

#endif /* GAME_TYPES_HSD_COBJ_H */
