/* Shadow-tree visibility: Visible (BBox_Cull) recurses into the children and
 * hides a culled subtree with Hide (BBox_HideAll), which clears every list with
 * HideList (BBox_HideEntries). The calls are auto-inlined into each other: the TU is
 * built with -inline deferred (which also emits the functions in reverse source
 * order, giving the target's Hide, HideList, Visible) and an inline depth of 7,
 * which reproduces the expansion depth of both recursive functions. */
#include "src/game/bbox/nokobbox_private.h"
extern unsigned char Cull_SphereInFrustum(Vec3 *, float);
extern unsigned char Cull_SphereVisible(Vec3 *, float);
#pragma inline_depth(7)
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
    for (l = box->head; l; l = l->next) l->dobj->flags |= 1;
}

void BBox_HideAll(BBox *box) {
    BBox_HideEntries(box);
    {
        BBox *c;
        for (c = box->child; c; c = c->next) BBox_HideAll(c);
    }
}
