#ifndef GAME_TYPES_HSD_JOBJ_H
#define GAME_TYPES_HSD_JOBJ_H

#include "game/types/Quat.h"
#include "game/types/Vec.h"
#include "game/types/HSD_ClassInfo.h"

struct HSD_DObj;
struct HSD_AObj;
struct HSD_RObj;

/* sysdolphin's joint object; members and offsets as in doldecomp/melee's
 * baselib/jobj.h (libs/melee). */
typedef struct HSD_JObj HSD_JObj;

/* HSD_JObj::flags, with the sysdolphin library's names. Bits 9-11 hold the
 * billboard type and bits 21-22 the joint type; the masks name each field. */
#define JOBJ_SKELETON           (1 << 0)
#define JOBJ_SKELETON_ROOT      (1 << 1)
#define JOBJ_ENVELOPE_MODEL     (1 << 2)
#define JOBJ_CLASSICAL_SCALING  (1 << 3)
#define JOBJ_HIDDEN             (1 << 4)
#define JOBJ_PTCL               (1 << 5)
#define JOBJ_MTX_DIRTY          (1 << 6)
#define JOBJ_LIGHTING           (1 << 7)
#define JOBJ_TEXGEN             (1 << 8)
#define JOBJ_BILLBOARD          (1 << 9)
#define JOBJ_VBILLBOARD         (2 << 9)
#define JOBJ_HBILLBOARD         (3 << 9)
#define JOBJ_RBILLBOARD         (4 << 9)
#define JOBJ_BILLBOARD_MASK     (7 << 9)
#define JOBJ_INSTANCE           (1 << 12)
#define JOBJ_PBILLBOARD         (1 << 13)
#define JOBJ_SPLINE             (1 << 14)
#define JOBJ_FLIP_IK            (1 << 15)
#define JOBJ_SPECULAR           (1 << 16)
#define JOBJ_USE_QUATERNION     (1 << 17)
#define JOBJ_OPA                (1 << 18)
#define JOBJ_XLU                (1 << 19)
#define JOBJ_TEXEDGE            (1 << 20)
#define JOBJ_JOINT1             (1 << 21)
#define JOBJ_JOINT2             (2 << 21)
#define JOBJ_EFFECTOR           (3 << 21)
#define JOBJ_JOINT_MASK         (3 << 21)
#define JOBJ_USER_DEFINED_MTX   (1 << 23)
#define JOBJ_MTX_INDEPEND_PARNT (1 << 24)
#define JOBJ_MTX_INDEPEND_SRT   (1 << 25)
#define JOBJ_ROOT_OPA           (1 << 28)
#define JOBJ_ROOT_XLU           (1 << 29)
#define JOBJ_ROOT_TEXEDGE       (1 << 30)

/* The class record every joint points at (sysdolphin's HSD_JObjInfo, 0x54
 * bytes): the object class record, then the joint methods; `animate` is the
 * callback HSD_AObjInterpretAnim runs for each animated joint. */
typedef struct HSD_JObjInfo {
    /* 0x000 */ HSD_ClassInfo parent;
    /* 0x03C */ int (*load)(struct HSD_JObj *jobj, void *desc);
    /* 0x040 */ void (*make_mtx)(struct HSD_JObj *jobj);
    /* 0x044 */ void (*make_pmtx)(struct HSD_JObj *jobj, float (*vmtx)[4], float (*pmtx)[4]);
    /* 0x048 */ void (*disp)(struct HSD_JObj *jobj, float (*vmtx)[4], float (*pmtx)[4], int trsp_mask, unsigned int rendermode);
    /* 0x04C */ void (*release_child)(struct HSD_JObj *jobj);
    /* 0x050 */ void (*animate)(void);
} HSD_JObjInfo;

struct HSD_JObj {
    /* 0x000 */ HSD_JObjInfo *class_info;
    /* 0x004 */ unsigned short ref_count;            /* HSD_Obj's two counts (melee's names) */
    /* 0x006 */ unsigned short ref_count_individual;
    /* 0x008 */ struct HSD_JObj *next;
    /* 0x00C */ struct HSD_JObj *parent;
    /* 0x010 */ struct HSD_JObj *child;
    /* 0x014 */ unsigned int flags;
    /* 0x018 */ struct HSD_DObj *dobj;
    /* 0x01C */ Quat rotate;
    /* 0x02C */ Vec scale;
    /* 0x038 */ Vec translate;
    /* 0x044 */ float mtx[3][4];
    /* 0x074 */ struct Vec *scl;
    /* 0x078 */ void *envelopemtx;
    /* 0x07C */ struct HSD_AObj *aobj;
    /* 0x080 */ struct HSD_RObj *robj;
    /* 0x084 */ void *id; /* HSD_IDKey: the HSD_Joint it was loaded from (jobj.c) */
};

#endif /* GAME_TYPES_HSD_JOBJ_H */
