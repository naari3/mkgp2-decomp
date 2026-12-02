#include "game/types/c_region.h"
C_REGION_BEGIN
/*
 * clCSAnim (csAnim.cpp): keyframed sprite animation node list.
 * .text 0x8013AB74..0x8013BA90
 *
 * CSAnim_Reset (Reset) is inlined into its callers here; the weak
 * out-of-line copy CW emits is superseded by the strong definition in
 * csAnim_Reset.c, which sits at the address following this TU.
 *
 * clCSModel_dtor is the CSAnim destructor: deleting `next` inlines the dtor
 * recursively up to the inline depth limit, and only the innermost level
 * calls the ResCtrl member dtor out of line (weak copy dtor_80082960).
 *
 * clCSAnim_update (clCSAnim::update) is C++ with exceptions on.
 */

typedef struct CSAnimKey {
    int type;
    int count;
    float x;
    float y;
    float u10;
    float u14;
    float u18;
    float r;
    float g;
    float b;
    float a;
} CSAnimKey;

C_REGION_END
#pragma cplusplus on
struct ResCtrl {
    int res;
    int pad1C;
    int res20;
    int pad24;
    ~ResCtrl() {}
};

struct CSAnim {
    int id;
    CSAnim *next;
    int flags;
    int frame;
    int index;
    CSAnimKey *keys;
    /* 0x18: ResCtrl sprite resource */
    ResCtrl res;
    unsigned char visible;
    float x;
    float y;
    float z;
    int pad38;
    int pad3C;
    float u40;
    float u44;
    float u48;
    unsigned int color[4];
    int pad5C;
    int u60;
    int u64;
    int u68;
    ~CSAnim();
};
#pragma cplusplus off
C_REGION_BEGIN
typedef struct CSAnim CSAnim;

/* .sdata2 0x806D7480..0x806D74A0 (owned): this flag word, the literals of
 * clCSAnim_update (1.0f, 255.0f, the int -> float conversion constant), then the
 * second flag word, defined after that function. */
const int lbl_806D7480 = 4;
extern const int lbl_806D7498;
/* .rodata 0x8035C678..0x8035C6B8 (owned) */
#pragma force_active on
extern const char lbl_8035C678[] = "csAnim.cpp";
extern const char lbl_8035C684[] = "clCSAnim::update() : ACT_JUMP    not found LABEL\n";
#pragma force_active reset

extern void SpriteHandle_DrawOnce(void *res, void *arg);
extern void OSPanic(const char *file, int line, const char *msg, ...);
extern void ResCtrl_Init(void *res);

void clCSAnim_update(CSAnim *n, float x, float y, float alpha);

inline void CSAnim_Reset(CSAnim *n) {
    n->flags = 2;
    n->frame = 0;
    n->index = 0;
}

void CSAnim_DrawTrack(CSAnim *n, void *arg, int id) {
    if ((id < 0 || n->id == id) && n->keys && (n->flags & 4)) {
        SpriteHandle_DrawOnce(&n->res, arg);
    }
    if (n->next) {
        CSAnim_DrawTrack(n->next, arg, id);
    }
}

C_REGION_END
#pragma cplusplus on
#pragma exceptions on
/* clCSAnim::update. C++ with exceptions on: the function has an extab entry. */
static inline unsigned int CSAnim_Pack2(float r, float g, float b, float a) {
    return ((unsigned char)(int)(255.0f * r) << 24) | ((unsigned char)(int)(255.0f * g) << 16) |
           ((unsigned char)(int)(255.0f * b) << 8) | (unsigned char)(int)a;
}

extern "C" void clCSAnim_update(CSAnim *n, float x, float y, float alpha) {
    CSAnimKey *k;
    CSAnimKey *k2;
    int i;
    float t;
    unsigned int c;
    float px;
    float py;
    float u10;
    float u14;

    if (n->next) {
        clCSAnim_update(n->next, x, y, alpha);
    }
    if (n->keys && (n->flags & 1)) {
        k = &n->keys[n->index];
        for (;;) {
            if (k->type == 0) {
                n->index++;
                n->frame = 0;
                k = &n->keys[n->index];
            } else if (k->type == 1) {
                if (n->frame < k->count) {
                    n->flags &= ~4;
                    if (n->flags & 2) {
                        n->flags &= ~2;
                    } else {
                        n->frame++;
                    }
                    return;
                }
                n->index++;
                n->frame = 0;
                k = &n->keys[n->index];
            } else if (k->type == 2) {
                if (n->frame < k->count) {
                    if (n->flags & 2) {
                        n->flags &= ~2;
                    } else {
                        n->frame++;
                    }
                    break;
                }
                n->index++;
                n->frame = 0;
                k = &n->keys[n->index];
            } else if (k->type == 3) {
                for (i = 0;; i++) {
                    if (n->keys[i].type == 5) {
                        OSPanic(lbl_8035C678, 0x86, lbl_8035C684);
                    }
                    if (n->keys[i].type == 0 && k->count == n->keys[i].count) {
                        n->index = i;
                        n->frame = 0;
                        k = &n->keys[n->index];
                        goto next;
                    }
                }
            } else if (k->type == 4) {
                n->flags |= lbl_806D7480;
                px = k->x;
                py = k->y;
                px += x;
                py += y;
                n->visible = 1;
                n->x = px;
                n->y = py;
                n->z = 1.0f;
                u10 = k->u10;
                u14 = k->u14;
                n->u44 = u10;
                n->u48 = u14;
                c = CSAnim_Pack2(k->r, k->g, k->b, 255.0f * k->a * alpha);
                n->color[0] = c;
                n->color[1] = c;
                n->color[2] = c;
                n->color[3] = c;
                return;
            } else {
                CSAnim_Reset(n);
                return;
            }
        next:;
        }
        n->flags |= lbl_806D7480;
        k2 = &n->keys[n->index + 1];
        t = (float)n->frame / (float)k->count;
        {
            /* What the float registers and the conversion slots of the target fix
             * (docs/regalloc_patterns.md, csAnim section): the colour start values are
             * named locals declared before the position results, and each float -> int
             * conversion is a statement of its own, in r, g, b, a order, before the stores. */
            float s10;
            float s14;
            float s18;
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
            s10 = k->u10 + t * (k2->u10 - k->u10);
            s14 = k->u14 + t * (k2->u14 - k->u14);
            s18 = k->u18 + t * (k2->u18 - k->u18);
            ir = (int)(255.0f * (r0 + t * (k2->r - r0)));
            ig = (int)(255.0f * (g0 + t * (k2->g - g0)));
            ib = (int)(255.0f * (b0 + t * (k2->b - b0)));
            ia = (int)(alpha * (255.0f * (a0 + t * (k2->a - a0))));
            n->visible = 1;
            n->x = qx + x;
            n->y = qy + y;
            n->z = 1.0f;
            n->u44 = s10;
            n->u48 = s14;
            n->u40 = s18;
            c = ((unsigned char)ir << 24) | ((unsigned char)ig << 16) | ((unsigned char)ib << 8) | (unsigned char)ia;
        }
        n->color[0] = c;
        n->color[1] = c;
        n->color[2] = c;
        n->color[3] = c;
    }
}
#pragma exceptions reset
#pragma cplusplus off
C_REGION_BEGIN

const int lbl_806D7498 = 1;

void CSAnim_ResetTrack(CSAnim *n, int id) {
    if (id < 0 || n->id == id) {
        CSAnim_Reset(n);
    }
    if (n->next) {
        CSAnim_ResetTrack(n->next, id);
    }
}

void CSAnim_PlayTrack(CSAnim *n, int id) {
    if ((id < 0 || n->id == id) && n->keys && !(n->flags & 1)) {
        CSAnim_Reset(n);
        n->flags |= lbl_806D7498;
    }
    if (n->next) {
        CSAnim_PlayTrack(n->next, id);
    }
}

void CSAnim_Append(CSAnim *n, CSAnim *add) {
    if (n->next) {
        CSAnim_Append(n->next, add);
        return;
    }
    n->next = add;
}

C_REGION_END
#pragma cplusplus on
#pragma exceptions on
void operator delete(void *p);

CSAnim::~CSAnim() {
    if (next) {
        delete next;
    }
}
#pragma exceptions reset
#pragma cplusplus off
C_REGION_BEGIN

CSAnim *clCSModel_ctor(CSAnim *n, int res, int res20, int mode, CSAnimKey *keys, int id) {
    n->id = id;
    n->keys = 0;
    ResCtrl_Init(&n->res);
    CSAnim_Reset(n);
    n->next = 0;
    if (keys == 0) {
        return n;
    }
    n->keys = keys;
    n->res.res = res;
    n->res.res20 = res20;
    if (res20 <= -1 || res20 >= 5) {
        n->res.res20 = 0;
    }
    switch (mode) {
    case 1:
        n->u60 = 1;
        n->u64 = 4;
        n->u68 = 1;
        break;
    default:
        n->u60 = 1;
        n->u64 = 4;
        n->u68 = 5;
        break;
    }
    return n;
}
C_REGION_END
