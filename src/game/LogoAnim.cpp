/*
 * 0x80141450..0x80141A6C: the goal logo (resource RES_GOAL) that the GP and
 * time-attack result boards put up (clCSResultGP, clCSResultTA): two
 * layers of the same sprite are scaled and faded in, held, and split apart
 * to the sides from a frame timer. clCSPartsGoal : clCTaskInterface :
 * clYTaskInterface; the unit emits all three vtables, records and names.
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
#include "game/GameIds.h"
#include "game/misc3d/Draw2D.h"
#include "game/SpriteHandle.h"

/* The first user of the task interfaces in link order: it emits their weak
 * tables and destructors, and clCTaskInterface frees through
 * the game's operator delete. */
#include "game/types/clCSPartsGoal.h"

extern "C" void clCSPartsGoal_Load(void) {
    PreloadResource(RES_GOAL);
}

clCSPartsGoal::clCSPartsGoal(int layer_, int id) : clCTaskInterface(id) {
    layer = layer_;
    done = 0;
    t = 0.0f;
}

clCSPartsGoal::~clCSPartsGoal() {}

/* The GOAL logo, drawn here frame by frame for 115 frames: it grows in
 * from frame 6, bounces at 15..21 while a white copy fades off, holds to
 * 100, then stretches; over it an added copy flashes out through frame
 * 23, and from 105 two added copies split left and right. */
void clCSPartsGoal::Update() {
    float t;
    float a;
    float s;
    float splitY, splitT, splitSy, splitSx, outSx, outSy;

    if (done) {
        finishState = 1;
        return;
    }
    t = this->t;
    if (t >= 6.0f) {
        if (t < 15.0f) {
            a = (t - 6.0f) / 9.0f;
            s = 0.7f * a + 0.3f;
            Draw2D_SpriteScaledRGBA(layer, 320.0f, 300.0f, s, s, 1.0f, 1.0f, 1.0f, a, RES_GOAL, DRAW2D_TINT);
        } else if (t < 18.0f) {
            s = 0.08f * ((t - 15.0f) / 3.0f) + 1.0f;
            Draw2D_SpriteScaledRGBA(layer, 320.0f, 300.0f, s, s, 1.0f, 1.0f, 1.0f, 1.0f, RES_GOAL, DRAW2D_TINT);
        } else if (t < 21.0f) {
            s = 1.08f - 0.08f * ((t - 18.0f) / 3.0f);
            Draw2D_SpriteScaledRGBA(layer, 320.0f, 300.0f, s, s, 1.0f, 1.0f, 1.0f, 1.0f, RES_GOAL, DRAW2D_TINT);
        } else if (t < 35.0f) {
            Draw2D_Sprite(layer, 320.0f, 300.0f, RES_GOAL);
            Draw2D_SpriteRGBA(layer, 320.0f, 300.0f, 1.0f, 1.0f, 1.0f, 1.0f - (t - 21.0f) / 14.0f,
                              RES_GOAL, DRAW2D_TINT);
        } else if (t < 100.0f) {
            Draw2D_Sprite(layer, 320.0f, 300.0f, RES_GOAL);
        } else if (t < 105.0f) {
            float outT = (t - 100.0f) / 5.0f;
            outSx = 1.0f - 0.05f * outT;
            outSy = 0.15f * outT + 1.0f;
            Draw2D_SpriteScaled(layer, 320.0f, 300.0f, outSx, outSy, RES_GOAL);
            Draw2D_SpriteScaledRGBA(layer, 320.0f, 300.0f, outSx, outSy, 1.0f, 1.0f, 1.0f, outT, RES_GOAL,
                                    DRAW2D_TINT);
        }
    }
    t = this->t;
    if (t < 12.0f) {
        a = t / 12.0f;
        s = 0.8f * a + 0.3f;
        Draw2D_SpriteScaledRGBA(layer, 320.0f, 300.0f, s, s, 1.0f, 1.0f, 1.0f, a, RES_GOAL, DRAW2D_ADD);
    } else if (t < 18.0f) {
        a = (t - 12.0f) / 6.0f;
        s = 0.15f * a + 1.1f;
        Draw2D_SpriteScaledRGBA(layer, 320.0f, 300.0f, s, s, 1.0f, 1.0f, 1.0f, 1.0f - 0.5f * a, RES_GOAL,
                                DRAW2D_ADD);
    } else if (t < 23.0f) {
        a = (t - 18.0f) / 5.0f;
        s = 0.25f * a + 1.25f;
        Draw2D_SpriteScaledRGBA(layer, 320.0f, 300.0f, s, s, 1.0f, 1.0f, 1.0f, 0.5f - 0.5f * a, RES_GOAL,
                                DRAW2D_ADD);
    } else if (t >= 105.0f) {
        splitT = (t - 105.0f) / 10.0f;
        splitSx = 0.85f * splitT + 0.95f;
        splitSy = 1.15f - 0.75f * splitT;
        Draw2D_SpriteScaledRGBA(layer, 320.0f - 106.0f * splitT, splitY = 300.0f - 4.0f * splitT,
                                splitSx, splitSy, 1.0f, 1.0f, 1.0f, splitT, RES_GOAL, DRAW2D_ADD);
        Draw2D_SpriteScaledRGBA(layer, 114.0f * splitT + 320.0f, splitY, splitSx, splitSy, 1.0f, 1.0f,
                                1.0f, splitT, RES_GOAL, DRAW2D_ADD);
    }
    this->t += 1.0f;
    if (this->t > 115.0f) {
        done = 1;
        this->t = 115.0f;
    }
}

void clCSPartsGoal::Draw() {
}
