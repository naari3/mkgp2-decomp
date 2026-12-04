/* ---- ShadowTreeFree.c ---- */
#include "game/ShadowTree_private.h"
static inline void FreeJoint(HSD_JObj *j) {
    if (j) {
        int has_dobj;
        if (j->flags & 0x4020) has_dobj = 0; else has_dobj = 1;
        if (has_dobj) {
            HSD_DObj *d = HSD_JObjGetDObj(j);
            while (d) {
                HSD_DObj *next = HSD_DObjGetNext(d);
                d->flags = 0; d->mobj = 0; d->pobj = 0;
                HSD_DObjRemove(d); g_shadowDObjCount--;
                d = next;
            }
            j->dobj = 0;
        } else if (j->flags & 0x4000) j->dobj = 0;
        else if (j->flags & 0x20) j->dobj = 0;
        if (!(j->flags & 0x1000)) ShadowTree_Free(j->child, 0);
        j->child = 0;
        ShadowTree_Free(j->next, 0);
        j->next = 0;
        HSD_JObjUnref(j); g_shadowJObjCount--;
    }
}
void ShadowTree_Free(HSD_JObj *j, unsigned char keep) {
    if (j) {
        int has_dobj;
        if (j->flags & 0x4020) has_dobj = 0; else has_dobj = 1;
        if (has_dobj) {
            HSD_DObj *d = HSD_JObjGetDObj(j);
            while (d) {
                HSD_DObj *next = ShadowDObjNext(d);
                d->flags = 0; d->mobj = 0; d->pobj = 0;
                HSD_DObjRemove(d); g_shadowDObjCount--;
                d = next;
            }
            j->dobj = 0;
        } else if (j->flags & 0x4000) j->dobj = 0;
        else if (j->flags & 0x20) j->dobj = 0;
        if (!(j->flags & 0x1000)) FreeJoint(j->child);
        j->child = 0;
        FreeJoint(j->next);
        j->next = 0;
        if (!keep) { HSD_JObjUnref(j); g_shadowJObjCount--; }
    }
}

/* ---- ShadowTreeClone.c ---- */
#pragma push
#pragma readonly_strings on
#include "game/ShadowTree_private.h"
void ShadowTree_CloneJoint(HSD_JObj *src, HSD_JObj *dst, HSD_JObj *parent, unsigned char root) {
    ShadowJointFields *s = (ShadowJointFields *)src;
    ShadowJointFields *d = (ShadowJointFields *)dst;
    if (!src || !dst || !parent) return;
    d->parent = parent;
    dst->flags = src->flags | 0x40;
    if (!root) {
        d->transform[0] = s->transform[0]; d->transform[1] = s->transform[1];
        d->transform[2] = s->transform[2]; d->transform[3] = s->transform[3];
        d->transform[4] = s->transform[4]; d->transform[5] = s->transform[5];
        d->transform[6] = s->transform[6]; d->transform[7] = s->transform[7];
        d->transform[8] = s->transform[8]; d->transform[9] = s->transform[9];
    }
    if (ShadowHasDObj(src)) {
        HSD_DObj *p = HSD_JObjGetDObj(src);
        HSD_DObj *prev = 0;
        while (p) {
            HSD_DObj *copy = HSD_DObjAlloc();
            g_shadowDObjCount++;
            if (!prev) HSD_JObjAddDObj(dst, copy);
            else HSD_DObjInsertNext(prev, copy);
            copy->flags = p->flags;
            copy->mobj = p->mobj;
            copy->pobj = p->pobj;
            prev = copy;
            p = ShadowDObjNext(p);
        }
    } else if (src->flags & 0x4000) dst->dobj = src->dobj;
    else if (src->flags & 0x20) dst->dobj = src->dobj;
    ShadowSetupMatrix(dst);
    if (src->flags & 0x1000) dst->child = src->child;
    else if (src->child) {
        dst->child = HSD_JObjAlloc();
        g_shadowJObjCount++;
        ShadowTree_CloneJoint(src->child, dst->child, dst, 0);
    } else dst->child = 0;
    if (!root && src->next) {
        dst->next = HSD_JObjAlloc();
        g_shadowJObjCount++;
        ShadowTree_CloneJoint(src->next, dst->next, parent, 0);
    } else dst->next = 0;
}
#pragma pop
