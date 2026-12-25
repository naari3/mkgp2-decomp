/*
 * clCSAnim (csAnim.cpp): keyframed sprite animation node list.
 * .text 0x8013AB74..0x8013BA90
 *
 * CSAnim_Reset (Reset) is inlined into its callers here; the weak
 * out-of-line copy CW emits is superseded by the strong definition in
 * csAnim_Reset.cpp, which sits at the address following this TU.
 *
 * clCSAnim_dtor is the clCSAnim destructor: deleting `next` inlines the dtor
 * recursively up to the inline depth limit, and only the innermost level
 * calls the ResCtrl member dtor out of line (weak copy __dt__7ResCtrlFv).
 *
 * clCSAnim::update (clCSAnim::update) is C++ with exceptions on.
 */

extern "C" {
#include "game/csAnim.h"
#include "game/types/CSAnimKey.h"

} /* extern "C" */
#include "game/types/clCSAnim.h"
extern "C" {
typedef struct clCSAnim clCSAnim;

/* .sdata2 0x806D7480..0x806D74A0 (owned): this flag word, the literals of
 * clCSAnim::update (1.0f, 255.0f, the int -> float conversion constant), then the
 * second flag word, defined after that function. */
const int kCSAnimFlagDone = 4;
extern const int kCSAnimFlagPlaying;
/* .rodata 0x8035C678..0x8035C6B8 (owned) */

#include "game/SpriteHandle.h"
#include "game/Debug.h"

inline void CSAnim_Reset(clCSAnim *n) {
    n->flags = 2;
    n->frame = 0;
    n->index = 0;
}

void clCSAnim::DrawTrack(int layer, int id) {
    if ((id < 0 || this->id == id) && this->keys && (this->flags & 4)) {
        SpriteHandle_DrawOnce(&this->res, layer);
    }
    if (this->next) {
        this->next->DrawTrack(layer, id);
    }
}

} /* extern "C" */
/* clCSAnim::update. C++ with exceptions on: the function has an extab entry. */
static inline unsigned int CSAnim_Pack2(float r, float g, float b, float a) {
    return ((unsigned char)(int)(255.0f * r) << 24) | ((unsigned char)(int)(255.0f * g) << 16) |
           ((unsigned char)(int)(255.0f * b) << 8) | (unsigned char)(int)a;
}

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
                this->index++;
                this->frame = 0;
                k = &this->keys[this->index];
            } else if (k->type == CSANIM_WAIT) {
                if (this->frame < k->count) {
                    this->flags &= ~4;
                    if (this->flags & 2) {
                        this->flags &= ~2;
                    } else {
                        this->frame++;
                    }
                    return;
                }
                this->index++;
                this->frame = 0;
                k = &this->keys[this->index];
            } else if (k->type == CSANIM_TWEEN) {
                if (this->frame < k->count) {
                    if (this->flags & 2) {
                        this->flags &= ~2;
                    } else {
                        this->frame++;
                    }
                    break;
                }
                this->index++;
                this->frame = 0;
                k = &this->keys[this->index];
            } else if (k->type == CSANIM_GOTO) {
                for (i = 0;; i++) {
                    if (this->keys[i].type == CSANIM_END) {
                        OSPanic("csAnim.cpp", 0x86, "clCSAnim::update() : ACT_JUMP    not found LABEL\012");
                    }
                    if (this->keys[i].type == CSANIM_LABEL && k->count == this->keys[i].count) {
                        this->index = i;
                        this->frame = 0;
                        k = &this->keys[this->index];
                        goto next;
                    }
                }
            } else if (k->type == CSANIM_HOLD) {
                this->flags |= kCSAnimFlagDone;
                px = k->x;
                py = k->y;
                px += x;
                py += y;
                this->res.flag = 1;
                this->res.x = px;
                this->res.y = py;
                this->res.z = 1.0f;
                holdScaleX = k->scaleX;
                holdScaleY = k->scaleY;
                this->res.scaleX = holdScaleX;
                this->res.scaleY = holdScaleY;
                c = CSAnim_Pack2(k->r, k->g, k->b, 255.0f * k->a * alpha);
                this->res.SetColor(c);
                return;
            } else {
                CSAnim_Reset(this);
                return;
            }
        next:;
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
            this->res.flag = 1;
            this->res.x = qx + x;
            this->res.y = qy + y;
            this->res.z = 1.0f;
            this->res.scaleX = scaleX;
            this->res.scaleY = scaleY;
            this->res.rotation = rot;
            c = ((unsigned char)ir << 24) | ((unsigned char)ig << 16) | ((unsigned char)ib << 8) | (unsigned char)ia;
        }
        this->res.SetColor(c);
    }
}
extern "C" {

const int kCSAnimFlagPlaying = 1;

void clCSAnim::ResetTrack(int id) {
    if (id < 0 || this->id == id) {
        CSAnim_Reset(this);
    }
    if (this->next) {
        this->next->ResetTrack(id);
    }
}

void clCSAnim::PlayTrack(int id) {
    if ((id < 0 || this->id == id) && this->keys && !(this->flags & 1)) {
        CSAnim_Reset(this);
        this->flags |= kCSAnimFlagPlaying;
    }
    if (this->next) {
        this->next->PlayTrack(id);
    }
}

void clCSAnim::Append(clCSAnim *add) {
    if (this->next) {
        this->next->Append(add);
        return;
    }
    this->next = add;
}

} /* extern "C" */
#include "game/types/operator_new.h"

clCSAnim::~clCSAnim() {
    if (next) {
        delete next;
    }
}

clCSAnim::clCSAnim(int resId, int res20, int mode, const void *keys_, int id_)
    : id(id_), keys(0) {
    CSAnim_Reset(this);
    next = 0;
    if (keys_ == 0) {
        return;
    }
    keys = (CSAnimKey *)keys_;
    res.resId = resId;
    res.mode = res20;
    if (res20 <= -1 || res20 >= 5) {
        res.mode = 0;
    }
    switch (mode) {
    case 1:
        res.blendMode = 1;
        res.blendSrc = 4;
        res.blendDst = 1;
        break;
    default:
        res.blendMode = 1;
        res.blendSrc = 4;
        res.blendDst = 5;
        break;
    }
}

