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

int tobj_reflection_offset_on;
f32 tobj_reflection_offset_v;
f32 tobj_reflection_offset_u;
void* tobj_uv_mtx;
/* mkgp2 additions: an extra matrix concatenated in front of UV texture
 * matrices, and an offset added to the reflection texture matrix. */
void HSD_TObjSetUVMtx(void* p)
{
    tobj_uv_mtx = p;
}

void HSD_TObjSetReflectionOffset(f32 a, f32 b)
{
    tobj_reflection_offset_u = a;
    tobj_reflection_offset_v = b;
    tobj_reflection_offset_on = 1;
}
