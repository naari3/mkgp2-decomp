#ifndef SYSDOLPHIN_BASELIB_JOBJ_H
#define SYSDOLPHIN_BASELIB_JOBJ_H

typedef struct HSD_AObj HSD_AObj;
typedef struct HSD_DObj HSD_DObj;
typedef struct HSD_RObj HSD_RObj;

#include "game/types/HSD_JObj.h"

#define JOBJ_PTCL     (1 << 5)   /* 0x00000020 */
#define JOBJ_INSTANCE (1 << 12)  /* 0x00001000 */
#define JOBJ_SPLINE   (1 << 14)  /* 0x00004000 */

extern void HSD_AObjReqAnim(HSD_AObj* aobj, float frame);
extern void HSD_DObjReqAnimAllByFlags(HSD_DObj* dobj, float frame, unsigned int flags);
extern void HSD_RObjReqAnimAllByFlags(HSD_RObj* robj, float frame, unsigned int flags);

void HSD_JObjReqAnimByFlags(HSD_JObj* jobj, unsigned int flags, float frame);

#endif
