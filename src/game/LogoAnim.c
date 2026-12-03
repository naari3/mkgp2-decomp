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
 * from clCSPartsGoal.h (Finish, generated first, and the two base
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
extern void Draw2D_SpriteScaledRGBA(int layer, float x, float y, float sx, float sy, float r, float g, float b, float a, int id, int flag);
extern void Draw2D_SpriteRGBA(int layer, float x, float y, float sx, float sy, float sz, float a, int id, int flag);
extern void Draw2D_SpriteScaled(int layer, float x, float y, float sx, float sy, int id, int flag);
extern void Draw2D_Sprite(int layer, float x, float y, int id, int flag);
extern void PreloadResource(int resId);
extern void MemoryManager_TimedFree(void *p);
}

/* The first user of the task interfaces in link order: it emits their weak
 * tables and destructors, and clCTaskInterface frees through
 * MemoryManager_TimedFree. */
#define CLYTASK_EMIT_VTABLES
#define CLYTASK_CLASS_DELETE
#include "game/types/clCSPartsGoal.h"

extern "C" void clCSPartsGoal_Load(void) {
    PreloadResource(0x139F);
}

extern "C++" clCSPartsGoal::clCSPartsGoal(int layer_, int id) : clCTaskInterface(id) {
    layer = layer_;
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
        self->finishState = 1;
        return;
    }
    t = self->t;
    if (t >= 6.0f) {
        if (t < 15.0f) {
            a = (t - 6.0f) / 9.0f;
            s = 0.7f * a + 0.3f;
            Draw2D_SpriteScaledRGBA(self->layer, 320.0f, 300.0f, s, s, 1.0f, 1.0f, 1.0f, a, 0x139F, 2);
        } else if (t < 18.0f) {
            s = 0.08f * ((t - 15.0f) / 3.0f) + 1.0f;
            Draw2D_SpriteScaledRGBA(self->layer, 320.0f, 300.0f, s, s, 1.0f, 1.0f, 1.0f, 1.0f, 0x139F, 2);
        } else if (t < 21.0f) {
            s = 1.08f - 0.08f * ((t - 18.0f) / 3.0f);
            Draw2D_SpriteScaledRGBA(self->layer, 320.0f, 300.0f, s, s, 1.0f, 1.0f, 1.0f, 1.0f, 0x139F, 2);
        } else if (t < 35.0f) {
            Draw2D_Sprite(self->layer, 320.0f, 300.0f, 0x139F, 0);
            Draw2D_SpriteRGBA(self->layer, 320.0f, 300.0f, 1.0f, 1.0f, 1.0f, 1.0f - (t - 21.0f) / 14.0f, 0x139F, 2);
        } else if (t < 100.0f) {
            Draw2D_Sprite(self->layer, 320.0f, 300.0f, 0x139F, 0);
        } else if (t < 105.0f) {
            outT = (t - 100.0f) / 5.0f;
            outSx = 1.0f - 0.05f * outT;
            outSy = 0.15f * outT + 1.0f;
            Draw2D_SpriteScaled(self->layer, 320.0f, 300.0f, outSx, outSy, 0x139F, 0);
            Draw2D_SpriteScaledRGBA(self->layer, 320.0f, 300.0f, outSx, outSy, 1.0f, 1.0f, 1.0f, outT, 0x139F, 2);
        }
    }
    t = self->t;
    if (t < 12.0f) {
        a = t / 12.0f;
        s = 0.8f * a + 0.3f;
        Draw2D_SpriteScaledRGBA(self->layer, 320.0f, 300.0f, s, s, 1.0f, 1.0f, 1.0f, a, 0x139F, 1);
    } else if (t < 18.0f) {
        a = (t - 12.0f) / 6.0f;
        s = 0.15f * a + 1.1f;
        Draw2D_SpriteScaledRGBA(self->layer, 320.0f, 300.0f, s, s, 1.0f, 1.0f, 1.0f, 1.0f - 0.5f * a, 0x139F, 1);
    } else if (t < 23.0f) {
        a = (t - 18.0f) / 5.0f;
        s = 0.25f * a + 1.25f;
        Draw2D_SpriteScaledRGBA(self->layer, 320.0f, 300.0f, s, s, 1.0f, 1.0f, 1.0f, 0.5f - 0.5f * a, 0x139F, 1);
    } else if (t >= 105.0f) {
        splitT = (t - 105.0f) / 10.0f;
        splitSx = 0.85f * splitT + 0.95f;
        splitSy = 1.15f - 0.75f * splitT;
        Draw2D_SpriteScaledRGBA(self->layer, 320.0f - 106.0f * splitT, splitY = 300.0f - 4.0f * splitT, splitSx, splitSy, 1.0f, 1.0f, 1.0f, splitT, 0x139F, 1);
        Draw2D_SpriteScaledRGBA(self->layer, 114.0f * splitT + 320.0f, splitY, splitSx, splitSy, 1.0f, 1.0f, 1.0f, splitT, 0x139F, 1);
    }
    self->t += 1.0f;
    if (self->t > 115.0f) {
        self->done = 1;
        self->t = 115.0f;
    }
}

extern "C++" void clCSPartsGoal::Draw() {
}
