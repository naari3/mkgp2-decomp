#include "game/SpriteAnimTraversal_private.h"

extern void SprSlot_Create(int, void *, short, short, short);
extern void SprSlot_SetUV(float *);
extern void SprSlot_SetColor(float, float, float, float);
extern void SprSlot_SetColorOffset(int, int, int, int);
extern void SprSlot_Commit(void);

static inline void SpriteAnim_DrawResources(SpriteAnim *s, SpriteAnimFrame *draw,
    float *composed, short rr, short gg, short bb, short aa,
    float cr, float cg, float cb, float newAlpha) {
    int n = draw->count;
    int first = draw->resource;
    int j;
    for (j = 0; j < n; j++) {
        SprSlot_Create(s->data->resources[first + j], s->resourceContext, rr, gg, bb);
        SprSlot_SetUV(composed);
        SprSlot_SetColor(cr, cg, cb, newAlpha);
        SprSlot_SetColorOffset(rr, gg, bb, aa);
        SprSlot_Commit();
    }
}

static inline void SpriteAnim_InitLayers(int *ids, int *sorted) {
    int i;
    for (i = 0; i < 120; i++) {
        ids[i] = -1;
        sorted[i] = -1;
    }
}

/* fakematch (regalloc): keep the four parent color components live before
 * the draw loop so the sorted layer cursor retains its original register.
 * natural: use the default loop-invariant optimization. */
#ifdef __MWERKS__
#pragma opt_loop_invariants off
#endif
void SpriteAnim_DrawFrames(SpriteAnim *s, SpriteAnimFrame *frames, float *matrix,
                   int r, int g, int b, int a, float alpha) {
    int sorted[120], ids[120];
    struct {
        SpriteAnimFrame *frame;
        int *next;
    } walk;
    int layerIndex;
    int count = 0, i, j, rank;
    short rr, gg, bb, aa;
    struct {
        short red, green, blue, opacity;
    } baseColor;

    SpriteAnim_InitLayers(ids, sorted);
    walk.frame = frames;
    walk.next = &ids[count];
    for (;; walk.frame++) {
        for (i = 0; i < count; i++) {
            int id = ids[i];
            if (id == walk.frame->layer) break;
        }
        if (i == count) {
            *walk.next++ = walk.frame->layer;
            count++;
        }
        if (walk.frame->flags & 1) break;
        if (count >= 120) return;
    }
    for (i = 0; i < count; i++) {
        rank = 0;
        for (j = 0; j < count; j++) {
            if (ids[j] < ids[i]) rank++;
        }
        sorted[rank] = ids[i];
    }
    baseColor.red = r;
    baseColor.green = g;
    baseColor.blue = b;
    baseColor.opacity = a;
    for (layerIndex = 0; layerIndex < count; layerIndex++) {
        SpriteAnimFrame *f;
        int desiredLayer;
        int resource = -1, child = -1, last = 0, index = 0;
        float composed[6];
        float newAlpha;
        desiredLayer = sorted[layerIndex];
        for (f = frames;; f++, index++) {
            if (f->layer == desiredLayer) {
                if (f->time > s->time) break;
                if (f->flags & 2) { resource = -1; child = -1; }
                if (f->resource != -1) { resource = index; child = -1; }
                if (f->child != 0) { resource = -1; child = index; }
                last = index;
            }
            if (f->flags & 1) break;
        }
        if (resource == -1 && child == -1) continue;
        f = &frames[last];
        SpriteAnim_Concat(composed, matrix, f->matrix);
        newAlpha = alpha * f->alpha;
        rr = baseColor.red + f->redOffset;
        gg = baseColor.green + f->greenOffset;
        bb = baseColor.blue + f->blueOffset;
        aa = baseColor.opacity + f->alphaOffset;
        if (resource != -1) {
            SpriteAnim_DrawResources(s, &frames[resource], composed, rr, gg, bb, aa,
                                     f->red, f->green, f->blue, newAlpha);
        } else {
            SpriteAnim_DrawFrames(s, frames[child].child, composed, rr, gg, bb, aa, newAlpha);
        }
    }
}
#pragma opt_loop_invariants reset
#ifdef __MWERKS__
#endif
