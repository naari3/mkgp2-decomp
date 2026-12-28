/* 0x801891C4..0x80189808, shadow-tree visibility: Visible shows or hides
 * each shadow of a box by its own sphere test and recurses into the
 * children; a box outside the frustum is hidden whole with Hide, which sets
 * the hidden bit on every shadow of the box and its children (HideList). The calls are auto-inlined into each other: the TU is built
 * with -inline deferred (which also emits the functions in reverse source
 * order, giving the target's Hide, HideList, Visible).
 *
 * ASSUMED: HideList and Hide carry one compiled-out assertion
 * each. Nothing of an assertion is left in a release build, but the inliner
 * counts the empty statement, and that weight gives the expansion depth of
 * both recursive functions (without it they expand one level deeper). What
 * was asserted is not recoverable (docs/thread_tips.md, "Draw utility TU,
 * solved"). */
#include "game/types/BBox.h"
extern "C" {
#include "game/Cull_SphereInFrustum.h"
}
#define BBOX_ASSERT(cond) ((void)0)

void BBox::Visible() {
    if (Cull_SphereInFrustum(&center, radius)) {
        {
            ShadowEntry *l;
            for (l = head; l; l = l->next) {
                if (!(l->jobj->flags & 0x10)) {
                    if (Cull_SphereVisible(&l->pos, l->radius)) {
                        l->dobj->flags &= ~1;
                    } else {
                        l->dobj->flags |= 1;
                    }
                }
            }
        }
        {
            BBox *c;
            for (c = child; c; c = c->next) {
                c->Visible();
            }
        }
    } else {
        Hide();
    }
}

void BBox::HideList() {
    ShadowEntry *l;
    BBOX_ASSERT(this);
    for (l = head; l; l = l->next) {
        l->dobj->flags |= 1;
    }
}

void BBox::Hide() {
    BBOX_ASSERT(this);
    HideList();
    {
        BBox *c;
        for (c = child; c; c = c->next) {
            c->Hide();
        }
    }
}
