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
    if (this->next) {
        this->next->Append(add);
        return;
    }
    this->next = add;
}

void clCSAnim::PlayTrack(int id) {
    if ((id < 0 || this->id == id) && this->keys && !(this->flags & 1)) {
        Reset();
        this->flags |= kCSAnimFlagPlaying;
    }
    if (this->next) {
        this->next->PlayTrack(id);
    }
}

void clCSAnim::ResetTrack(int id) {
    if (id < 0 || this->id == id) {
        Reset();
    }
    if (this->next) {
        this->next->ResetTrack(id);
    }
}

static inline unsigned int CSAnim_Pack2(float r, float g, float b, float a) {
    return Color_PackRGBA((int)(255.0f * r), (int)(255.0f * g), (int)(255.0f * b), (int)a);
}

void clCSAnim::StepFrame() {
    if (this->flags & 2) {
        this->flags &= ~2;
    } else {
        this->frame++;
    }
}

CSAnimKey *clCSAnim::NextKey() {
    this->index++;
    this->frame = 0;
    return &this->keys[this->index];
}

/* One frame (the chained animation first): walks the keys from the current
 * one, skipping labels, waiting, following gotos to their label; a tween
 * key draws the sprite between it and the next key at (x, y), a hold key
 * draws it as the key says and marks the animation done, the end key
 * resets it. alpha scales the keys' alpha. */
void clCSAnim::update(float x, float y, float alpha) {
    CSAnimKey *k;
    CSAnimKey *k2;
    int i;
    float t;
    unsigned int c;
    float px;
    float py;
    float holdScaleX;
    float holdScaleY;

    if (this->next) {
        this->next->update(x, y, alpha);
    }
    if (this->keys && (this->flags & 1)) {
        k = &this->keys[this->index];
        for (;;) {
            if (k->type == CSANIM_LABEL) {
                k = NextKey();
            } else if (k->type == CSANIM_WAIT) {
                if (this->frame < k->count) {
                    this->flags &= ~4;
                    StepFrame();
                    return;
                }
                k = NextKey();
            } else if (k->type == CSANIM_TWEEN) {
                if (this->frame < k->count) {
                    StepFrame();
                    break;
                }
                k = NextKey();
            } else if (k->type == CSANIM_GOTO) {
                for (i = 0;; i++) {
                    if (this->keys[i].type == CSANIM_END) {
                        OSPanic("csAnim.cpp", 0x86, "clCSAnim::update() : ACT_JUMP    not found LABEL\012");
                    }
                    if (this->keys[i].type == CSANIM_LABEL && k->count == this->keys[i].count) {
                        this->index = i;
                        this->frame = 0;
                        k = &this->keys[this->index];
                        break;
                    }
                }
            } else if (k->type == CSANIM_HOLD) {
                this->flags |= kCSAnimFlagDone;
                px = k->x;
                py = k->y;
                px += x;
                py += y;
                this->res.Show(px, py, 1.0f);
                holdScaleX = k->scaleX;
                holdScaleY = k->scaleY;
                this->res.SetScaleXY(holdScaleX, holdScaleY);
                c = CSAnim_Pack2(k->r, k->g, k->b, 255.0f * k->a * alpha);
                this->res.SetColor(c);
                return;
            } else {
                Reset();
                return;
            }
        }
        this->flags |= kCSAnimFlagDone;
        k2 = &this->keys[this->index + 1];
        t = (float)this->frame / (float)k->count;
        {
            /* What the float registers and the conversion slots of the target fix
             * (docs/regalloc_patterns.md, csAnim section): the colour start values are
             * named locals declared before the position results, and each float -> int
             * conversion is a statement of its own, in r, g, b, a order, before the stores. */
            float scaleX;
            float scaleY;
            float rot;
            float r0;
            float g0;
            float b0;
            float a0;
            float qx;
            float qy;
            int ir;
            int ig;
            int ib;
            int ia;
            qx = k->x + t * (k2->x - k->x);
            qy = k->y + t * (k2->y - k->y);
            r0 = k->r;
            g0 = k->g;
            b0 = k->b;
            a0 = k->a;
            scaleX = k->scaleX + t * (k2->scaleX - k->scaleX);
            scaleY = k->scaleY + t * (k2->scaleY - k->scaleY);
            rot = k->rotation + t * (k2->rotation - k->rotation);
            ir = (int)(255.0f * (r0 + t * (k2->r - r0)));
            ig = (int)(255.0f * (g0 + t * (k2->g - g0)));
            ib = (int)(255.0f * (b0 + t * (k2->b - b0)));
            ia = (int)(alpha * (255.0f * (a0 + t * (k2->a - a0))));
            this->res.Show(qx + x, qy + y, 1.0f);
            this->res.SetScaleXY(scaleX, scaleY);
            this->res.rotation = rot;
            c = Color_PackRGBA(ir, ig, ib, ia);
        }
        this->res.SetColor(c);
    }
}
void clCSAnim::DrawTrack(int layer, int id) {
    if ((id < 0 || this->id == id) && this->keys && (this->flags & 4)) {
        this->res.DrawOnce(layer);
    }
    if (this->next) {
        this->next->DrawTrack(layer, id);
    }
}
