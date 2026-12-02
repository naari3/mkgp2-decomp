#include "game/types/c_region.h"
C_REGION_BEGIN
/*
 * A small sprite animation object (resource 0x139F): two layers of the
 * same sprite are scaled and faded in, held, and scaled back out from a
 * frame timer: clCSPartsGoal : clCTaskInterface : clYTaskInterface. The unit
 * emits all three vtables, records and names.
 *
 * Built with `-inline deferred` and `-sym on` like the original, so the
 * definitions below are in reverse address order, and the inline members
 * from clCSPartsGoal.h (Delete, generated first, and the two base
 * destructors, generated after the constructor) go to that header's .text
 * after this file's.
 *
 * The update keeps its seven scale/alpha temps at function scope, declared
 * in the order below: MWCC numbers locals in reverse declaration order and
 * hands out f28..f31 from that (regalloc_patterns 51). The release helper
 * is C++ `delete` through the virtual destructor.
 */
C_REGION_END
#pragma cplusplus on

extern "C" {
extern char __vt__13clCSPartsGoal[];
#ifdef __MWERKS__
extern void Draw2D_SpriteScaledRGBA(void *obj, int id, int flag, float x, float y, float sx, float sy, float r, float g, float b, float a);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern void Draw2D_SpriteScaledRGBA(void *, int, float, float, float, float, float, float, float, float, int);
static inline void fn_8016918C_Reordered(void *obj, int id, int flag, float x, float y, float sx, float sy, float r, float g, float b, float a) { Draw2D_SpriteScaledRGBA(obj, id, x, y, sx, sy, r, g, b, a, flag); }
#define Draw2D_SpriteScaledRGBA fn_8016918C_Reordered
#endif
#ifdef __MWERKS__
extern void Draw2D_SpriteRGBA(void *obj, int id, int flag, float x, float y, float sx, float sy, float sz, float a);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern void Draw2D_SpriteRGBA(void *, int, float, float, float, float, float, float, int);
static inline void fn_80169468_Reordered(void *obj, int id, int flag, float x, float y, float sx, float sy, float sz, float a) { Draw2D_SpriteRGBA(obj, id, x, y, sx, sy, sz, a, flag); }
#define Draw2D_SpriteRGBA fn_80169468_Reordered
#endif
#ifdef __MWERKS__
extern void Draw2D_SpriteScaled(void *obj, int id, int flag, float x, float y, float sx, float sy);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern void Draw2D_SpriteScaled(void *, int, float, float, float, float, int);
static inline void fn_801697C0_Reordered(void *obj, int id, int flag, float x, float y, float sx, float sy) { Draw2D_SpriteScaled(obj, id, x, y, sx, sy, flag); }
#define Draw2D_SpriteScaled fn_801697C0_Reordered
#endif
#ifdef __MWERKS__
extern void Draw2D_Sprite(void *obj, int id, int flag, float x, float y);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern void Draw2D_Sprite(void *, int, float, float, int);
static inline void fn_801698B4_Reordered(void *obj, int id, int flag, float x, float y) { Draw2D_Sprite(obj, id, x, y, flag); }
#define Draw2D_Sprite fn_801698B4_Reordered
#endif
extern void PreloadResource(int resId);
extern void MemoryManager_TimedFree(void *p);
}

#include "game/types/clCSPartsGoal.h"

extern "C" void clCSPartsGoal_Load(void) {
    PreloadResource(0x139F);
}

extern "C++" clCSPartsGoal::clCSPartsGoal(void *o, int a) : clCTaskInterface(a) {
    obj = o;
    done = 0;
    t = 0.0f;
}

extern "C++" clCSPartsGoal::~clCSPartsGoal() {}

extern "C++" void clCSPartsGoal::Update() {
    clCSPartsGoal *self = this;
    float t;
    float a;
    float s;
    float splitY, splitT, splitSy, splitSx, outSx, outSy, outT;

    if (self->done) {
        self->fC = 1;
        return;
    }
    t = self->t;
    if (t >= 6.0f) {
        if (t < 15.0f) {
            a = (t - 6.0f) / 9.0f;
            s = 0.7f * a + 0.3f;
            Draw2D_SpriteScaledRGBA(self->obj, 0x139F, 2, 320.0f, 300.0f, s, s, 1.0f, 1.0f, 1.0f, a);
        } else if (t < 18.0f) {
            s = 0.08f * ((t - 15.0f) / 3.0f) + 1.0f;
            Draw2D_SpriteScaledRGBA(self->obj, 0x139F, 2, 320.0f, 300.0f, s, s, 1.0f, 1.0f, 1.0f, 1.0f);
        } else if (t < 21.0f) {
            s = 1.08f - 0.08f * ((t - 18.0f) / 3.0f);
            Draw2D_SpriteScaledRGBA(self->obj, 0x139F, 2, 320.0f, 300.0f, s, s, 1.0f, 1.0f, 1.0f, 1.0f);
        } else if (t < 35.0f) {
            Draw2D_Sprite(self->obj, 0x139F, 0, 320.0f, 300.0f);
            Draw2D_SpriteRGBA(self->obj, 0x139F, 2, 320.0f, 300.0f, 1.0f, 1.0f, 1.0f, 1.0f - (t - 21.0f) / 14.0f);
        } else if (t < 100.0f) {
            Draw2D_Sprite(self->obj, 0x139F, 0, 320.0f, 300.0f);
        } else if (t < 105.0f) {
            outT = (t - 100.0f) / 5.0f;
            outSx = 1.0f - 0.05f * outT;
            outSy = 0.15f * outT + 1.0f;
            Draw2D_SpriteScaled(self->obj, 0x139F, 0, 320.0f, 300.0f, outSx, outSy);
            Draw2D_SpriteScaledRGBA(self->obj, 0x139F, 2, 320.0f, 300.0f, outSx, outSy, 1.0f, 1.0f, 1.0f, outT);
        }
    }
    t = self->t;
    if (t < 12.0f) {
        a = t / 12.0f;
        s = 0.8f * a + 0.3f;
        Draw2D_SpriteScaledRGBA(self->obj, 0x139F, 1, 320.0f, 300.0f, s, s, 1.0f, 1.0f, 1.0f, a);
    } else if (t < 18.0f) {
        a = (t - 12.0f) / 6.0f;
        s = 0.15f * a + 1.1f;
        Draw2D_SpriteScaledRGBA(self->obj, 0x139F, 1, 320.0f, 300.0f, s, s, 1.0f, 1.0f, 1.0f, 1.0f - 0.5f * a);
    } else if (t < 23.0f) {
        a = (t - 18.0f) / 5.0f;
        s = 0.25f * a + 1.25f;
        Draw2D_SpriteScaledRGBA(self->obj, 0x139F, 1, 320.0f, 300.0f, s, s, 1.0f, 1.0f, 1.0f, 0.5f - 0.5f * a);
    } else if (t >= 105.0f) {
        splitT = (t - 105.0f) / 10.0f;
        splitSx = 0.85f * splitT + 0.95f;
        splitSy = 1.15f - 0.75f * splitT;
        Draw2D_SpriteScaledRGBA(self->obj, 0x139F, 1, 320.0f - 106.0f * splitT, splitY = 300.0f - 4.0f * splitT, splitSx, splitSy, 1.0f, 1.0f, 1.0f, splitT);
        Draw2D_SpriteScaledRGBA(self->obj, 0x139F, 1, 114.0f * splitT + 320.0f, splitY, splitSx, splitSy, 1.0f, 1.0f, 1.0f, splitT);
    }
    self->t += 1.0f;
    if (self->t > 115.0f) {
        self->done = 1;
        self->t = 115.0f;
    }
}

extern "C++" void clCSPartsGoal::Draw() {
}
