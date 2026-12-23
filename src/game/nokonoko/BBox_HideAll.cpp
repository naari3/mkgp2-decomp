/* Shadow-tree visibility: Visible (BBox_Cull) recurses into the children and
 * hides a culled subtree with Hide (BBox_HideAll), which clears every list with
 * HideList (BBox_HideEntries). The calls are auto-inlined into each other: the TU is
 * built with -inline deferred (which also emits the functions in reverse source
 * order, giving the target's Hide, HideList, Visible).
 *
 * ASSUMED: BBox_HideEntries and BBox_HideAll carry one compiled-out assertion
 * each. Nothing of an assertion is left in a release build, but the inliner
 * counts the empty statement, and that weight gives the expansion depth of
 * both recursive functions (without it they expand one level deeper). What
 * was asserted is not recoverable (docs/thread_tips.md, "Draw utility TU,
 * solved"). */
extern "C" {
#include "game/types/BBox.h"
extern unsigned char Cull_SphereInFrustum(Vec3 *, float);
extern unsigned char Cull_SphereVisible(Vec3 *, float);
#define BBOX_ASSERT(cond) ((void)0)
void BBox_HideEntries(BBox *);
void BBox_HideAll(BBox *);

void BBox_Cull(BBox *box) {
    if (Cull_SphereInFrustum(&box->center, box->radius)) {
        {
            ShadowEntry *l;
            for (l = box->head; l; l = l->next) {
                if (!(l->jobj->flags & 0x10)) {
                    if (Cull_SphereVisible(&l->pos, l->radius)) l->dobj->flags &= ~1;
                    else l->dobj->flags |= 1;
                }
            }
        }
        {
            BBox *c;
            for (c = box->child; c; c = c->next) BBox_Cull(c);
        }
    } else {
        BBox_HideAll(box);
    }
}

void BBox_HideEntries(BBox *box) {
    ShadowEntry *l;
    BBOX_ASSERT(box);
    for (l = box->head; l; l = l->next) l->dobj->flags |= 1;
}

void BBox_HideAll(BBox *box) {
    BBOX_ASSERT(box);
    BBox_HideEntries(box);
    {
        BBox *c;
        for (c = box->child; c; c = c->next) BBox_HideAll(c);
    }
}
} /* extern "C" */
