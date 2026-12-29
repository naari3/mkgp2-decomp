/*
 * clCSAnim (csAnim.cpp): keyframed sprite animation node list.
 * .text 0x8013AB74..0x8013BA90
 *
 * Built with -inline deferred,auto: the functions are generated from the last
 * to the first, so the source runs against the addresses.
 *
 * The clCSAnim destructor: deleting `next` inlines the dtor
 * recursively up to the inline depth limit, and only the innermost level
 * calls the ResCtrl member dtor out of line (weak copy __dt__7ResCtrlFv).
 */

#include <dolphin/gx/GXEnum.h>
#include "game/csAnim.h"
#include "game/types/CSAnimKey.h"
#include "game/SpriteHandle.h"
#include "game/Debug.h"
#include "game/types/clCSAnim.h"
#include "game/types/operator_new.h"
#include "game/ColorPack.h"

/* .sdata2 0x806D7480..0x806D74A0: each flag word enters the pool at the first
 * function that uses it. */
static const int kCSAnimFlagPlaying = 1;
static const int kCSAnimFlagDone = 4;

void clCSAnim::Reset() {
    flags = 2;
    frame = 0;
    index = 0;
}

/* A sprite animation of resource resId run by the key list keys_ (none:
 * an empty animation); tevMode outside 0..4 becomes modulate, mode 1 blends
 * additively, others with alpha. */
clCSAnim::clCSAnim(int resId, int tevMode, int mode, const void *keys_, int id_) : id(id_), keys(0) {
    Reset();
    next = 0;
    if (keys_ == 0) {
        return;
    }
    keys = (CSAnimKey *)keys_;
    res.resId = resId;
    res.mode = tevMode;
    if (tevMode <= -1 || tevMode >= 5) {
        res.mode = RESCTRL_TEV_MODULATE;
    }
    switch (mode) {
    case 1: /* additive */
        res.blendMode = GX_BM_BLEND;
        res.blendSrc = GX_BL_SRCALPHA;
        res.blendDst = GX_BL_ONE;
        break;
    default:
        res.blendMode = GX_BM_BLEND;
        res.blendSrc = GX_BL_SRCALPHA;
        res.blendDst = GX_BL_INVSRCALPHA;
        break;
    }
}

clCSAnim::~clCSAnim() {
    if (next) {
        delete next;
    }
}

void clCSAnim::Append(clCSAnim *add) {
    if (next) {
        next->Append(add);
        return;
    }
    next = add;
}

void clCSAnim::PlayTrack(int id) {
    if ((id < 0 || this->id == id) && keys && !(flags & 1)) {
        Reset();
        flags |= kCSAnimFlagPlaying;
    }
    if (next) {
        next->PlayTrack(id);
    }
}

void clCSAnim::ResetTrack(int id) {
    if (id < 0 || this->id == id) {
        Reset();
    }
    if (next) {
        next->ResetTrack(id);
    }
}

void clCSAnim::StepFrame() {
    if (flags & 2) {
        flags &= ~2;
    } else {
        frame++;
    }
}

CSAnimKey *clCSAnim::NextKey() {
    index++;
    frame = 0;
    return &keys[index];
}

/* One frame (the chained animation first): walks the keys from the current
 * one, skipping labels, waiting, following gotos to their label; a tween
 * key draws the sprite between it and the next key at (x, y), a hold key
 * draws it as the key says and marks the animation done, the end key
 * resets it. alpha scales the keys' alpha. */
void clCSAnim::update(float x, float y, float alpha) {
    unsigned int color;
    float px;

    if (next) {
        next->update(x, y, alpha);
    }
    if (keys && (flags & 1)) {
        CSAnimKey *key = &keys[index];
        for (;;) {
            if (key->type == CSANIM_LABEL) {
                key = NextKey();
            } else if (key->type == CSANIM_WAIT) {
                if (frame < key->count) {
                    flags &= ~4;
                    StepFrame();
                    return;
                }
                key = NextKey();
            } else if (key->type == CSANIM_TWEEN) {
                if (frame < key->count) {
                    StepFrame();
                    break;
                }
                key = NextKey();
            } else if (key->type == CSANIM_GOTO) {
                for (int i = 0;; i++) {
                    if (keys[i].type == CSANIM_END) {
                        OSPanic(__FILE__, 0x86, "clCSAnim::update() : ACT_JUMP    not found LABEL\012");
                    }
                    if (keys[i].type == CSANIM_LABEL && key->count == keys[i].count) {
                        index = i;
                        frame = 0;
                        key = &keys[index];
                        break;
                    }
                }
            } else if (key->type == CSANIM_HOLD) {
                flags |= kCSAnimFlagDone;
                px = key->x;
                float py = key->y;
                px += x;
                py += y;
                res.Show(px, py, 1.0f);
                float holdScaleX = key->scaleX;
                float holdScaleY = key->scaleY;
                res.SetScaleXY(holdScaleX, holdScaleY);
                color = Color_PackRGBA((int)(255.0f * key->r), (int)(255.0f * key->g), (int)(255.0f * key->b), (int)(255.0f * key->a * alpha));
                res.SetColor(color);
                return;
            } else {
                Reset();
                return;
            }
        }
        flags |= kCSAnimFlagDone;
        CSAnimKey *nextKey = &keys[index + 1];
        float progress = (float)frame / (float)key->count;
        {
            float px = key->x + progress * (nextKey->x - key->x);
            float py = key->y + progress * (nextKey->y - key->y);
            float scaleX = key->scaleX + progress * (nextKey->scaleX - key->scaleX);
            float scaleY = key->scaleY + progress * (nextKey->scaleY - key->scaleY);
            float rot = key->rotation + progress * (nextKey->rotation - key->rotation);
            int red = (int)(255.0f * (key->r + progress * (nextKey->r - key->r)));
            int green = (int)(255.0f * (key->g + progress * (nextKey->g - key->g)));
            int blue = (int)(255.0f * (key->b + progress * (nextKey->b - key->b)));
            int opacity = (int)(alpha * (255.0f * (key->a + progress * (nextKey->a - key->a))));
            res.Show(px + x, py + y, 1.0f);
            res.SetScaleXY(scaleX, scaleY);
            res.rotation = rot;
            color = Color_PackRGBA(red, green, blue, opacity);
        }
        res.SetColor(color);
    }
}
void clCSAnim::DrawTrack(int layer, int id) {
    if ((id < 0 || this->id == id) && keys && (flags & 4)) {
        res.DrawOnce(layer);
    }
    if (next) {
        next->DrawTrack(layer, id);
    }
}
