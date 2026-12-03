#include "tobj.h"

#include <placeholder.h>
#include <string.h>

#include "aobj.h"
#include "cobj.h"
#include "debug.h"
#include "lobj.h"
#include "memory.h"
#include "mtx.h"
#include "tev.h"
#include <dolphin/gx.h>
#include <dolphin/mtx.h>

#define FLT_EPSILON 1.00000001335e-10F

extern f32 tobj_reflection_offset_u;
extern f32 tobj_reflection_offset_v;
extern int tobj_reflection_offset_on;
void HSD_TObjClearReflectionOffset(void)
{
    tobj_reflection_offset_on = 0;
    tobj_reflection_offset_v = tobj_reflection_offset_u = 0.0F;
}

