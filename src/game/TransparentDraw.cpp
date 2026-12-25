/*
 * TransparentDraw @ 0x80065990..0x8006609C (.text)
 *
 * Transparent-draw entry registration / destruction / sort-and-dispatch.
 * A global slot table (g_transparentDrawSlots, 32 slots of 0x14 bytes in .bss) holds
 * registered entries; SortAndDispatch links their draw objects into a chain
 * (head in g_transparentDrawHead) ordered by squared XZ camera distance.
 *
 * Functions:
 *   0x80065990 TransparentDraw_InitEntry        (0x1E4)
 *   0x80065B74 TransparentDraw_DestroyEntry     (0xE8)
 *   0x80065C5C TransparentDraw_ResetEntry       (0x40)
 *   0x80065C9C TransparentDraw_SortAndDispatch  (0x33C)
 *   0x80065FD8 TransparentDraw_RemoveByOwner    (0xC4)
 */

extern "C" {
#include "game/TransparentDraw.h"
#include "game/types/Vec3.h"
#include "game/Scene3D.h"

#include "game/types/TDrawEntry.h"

/* slot table row (0x14 bytes) */
#include "game/types/TDrawSlot.h"

extern unsigned char g_transparentDrawActive;  /* .sbss: transparent draw system active */
extern TDrawObj *g_transparentDrawHead;      /* .sbss: draw chain head */
extern TDrawSlot g_transparentDrawSlots[32];  /* .bss: slot table */

/* kept local: with sysdolphin/baselib/lobj.h in place of the local copies this unit does not build */
extern TDrawObj *HSD_LObjLoadDesc(void *);
#include "game/MemoryManager_Alloc.h"
#include "game/clGame.h"
/* dolphin/mtx.h needs MSL's <stdarg.h>, which is not on the game units' include path */
extern void PSMTXCopy(void *, float (*)[4]);
extern void PSMTXMultVec(float (*)[4], Vec3 *, Vec3 *);
/* kept local: with sysdolphin/baselib/lobj.h in place of the local copies this unit does not build */
extern void HSD_LObjDeleteCurrentAll(int);
extern void HSD_LObjAddCurrent(TDrawObj *);


/* Light types (HSD LOBJ_TYPE_MASK). */
enum { TDRAW_LIGHT_INFINITE = 1, TDRAW_LIGHT_POINT = 2, TDRAW_LIGHT_SPOT = 3 };

int TransparentDraw_InitEntry(TDrawEntry *self, BuiltinLightDesc *desc) {
    if (self->handle != 0) {
        return 0;
    }

    self->desc.class_name = 0;
    self->desc.next = 0;
    self->desc.flags = desc->flags;
    self->desc.attnflags = desc->attnflags;
    self->desc.color[0] = desc->color[0];
    self->desc.color[1] = desc->color[1];
    self->desc.color[2] = desc->color[2];
    self->desc.color[3] = desc->color[3];

    if (desc->position != 0) {
        self->desc.position = &self->position;
        self->position.class_name = 0;
        self->position.pos[0] = desc->position->pos[0];
        self->position.pos[1] = desc->position->pos[1];
        self->position.pos[2] = desc->position->pos[2];
        self->position.robjdesc = 0;
    } else {
        self->desc.position = 0;
    }

    if (desc->interest != 0) {
        self->desc.interest = &self->interest;
        self->interest.class_name = 0;
        self->interest.pos[0] = desc->interest->pos[0];
        self->interest.pos[1] = desc->interest->pos[1];
        self->interest.pos[2] = desc->interest->pos[2];
        self->interest.robjdesc = 0;
    } else {
        self->desc.interest = 0;
    }

    switch (self->desc.flags & 3) {
    case TDRAW_LIGHT_INFINITE:
        self->desc.u = &self->shininess;
        self->shininess = *(float *)desc->u;
        break;
    case TDRAW_LIGHT_POINT:
        self->desc.u = &self->point;
        self->point.ref_br = ((BuiltinLightPointDesc *)desc->u)->ref_br;
        self->point.ref_dist = ((BuiltinLightPointDesc *)desc->u)->ref_dist;
        self->point.dist_func = ((BuiltinLightPointDesc *)desc->u)->dist_func;
        break;
    case TDRAW_LIGHT_SPOT:
        self->desc.u = &self->spot;
        self->spot.cutoff = ((BuiltinLightSpotDesc *)desc->u)->cutoff;
        self->spot.spot_func = ((BuiltinLightSpotDesc *)desc->u)->spot_func;
        self->spot.ref_br = ((BuiltinLightSpotDesc *)desc->u)->ref_br;
        self->spot.ref_dist = ((BuiltinLightSpotDesc *)desc->u)->ref_dist;
        self->spot.dist_func = ((BuiltinLightSpotDesc *)desc->u)->dist_func;
        break;
    default:
        self->desc.u = 0;
        break;
    }

    self->handle = HSD_LObjLoadDesc(&self->desc);
    return 1;
}

/* DestroyEntry is the CW deleting destructor of the entry (hidden short
 * flag, `delete this` when flag > 0). The handle release mirrors the
 * canonical HSD ref_DEC / hsdDelete inlines (object.h / class.h). The
 * mangled names are bridged in tools/extab_user_renames.json:
 * __dt__15TDrawEntryOwnerFv -> TransparentDraw_DestroyEntry.
 */
} /* extern "C" */

static inline int TDraw_RefDec(TDrawObj *obj) {
    unsigned char unreferenced;
    if ((unreferenced = (obj->refcount == (unsigned short)0xFFFF))) {
        return unreferenced;
    }
    return obj->refcount-- == 0;
}

static inline void TDraw_Delete(TDrawObj *obj) {
    if (obj != 0) {
        obj->vt->fn30(obj);
        obj->vt->fn34(obj);
    }
}

static inline void TDraw_Unref(TDrawObj *obj) {
    if (obj != 0 && TDraw_RefDec(obj)) {
        TDraw_Delete(obj);
    }
}

struct TDrawEntryOwner {
    TDrawObj *handle;
    ~TDrawEntryOwner();
};

TDrawEntryOwner::~TDrawEntryOwner() {
    if (handle != 0) {
        handle->next = 0;
        TDraw_Unref(handle);
        handle = 0;
    }
}

extern "C" {

extern "C++" TDrawEntry::TDrawEntry() {
    handle = 0;
    desc.class_name = 0;
    desc.next = 0;
    desc.flags = 0xD;
    desc.attnflags = 0;
    desc.color[0] = 0x7F;
    desc.color[1] = 0x7F;
    desc.color[2] = 0x7F;
    desc.color[3] = 0;
    desc.position = 0;
    desc.interest = 0;
    desc.u = 0;
}

int TransparentDraw_SortAndDispatch(void) {
    TDrawObj *chain;
    int i;
    float mtx[3][4];
    Vec3 cam;
    Vec3 v;

    if (g_transparentDrawActive == 0) {
        return 0;
    }

    g_transparentDrawHead = 0;

    {
        int n;
        for (n = 0; n < 32; n++) {
            if (g_transparentDrawSlots[n].owner != -1 && g_transparentDrawSlots[n].state == 0) {
                g_transparentDrawHead = g_transparentDrawSlots[n].entry->handle;
                chain = g_transparentDrawHead;
                break;
            }
        }
    }

    HSD_LObjDeleteCurrentAll(0);

    if (g_transparentDrawHead == 0) {
        return 0;
    }

    PSMTXCopy(CObj_GetViewMatrix_Cached(GetCourseScene3D()), mtx);
    mtx[2][3] = 0.0f;
    mtx[1][3] = 0.0f;
    mtx[0][3] = 0.0f;
    CObj_GetEyePosition(GetCourseScene3D(), &cam);

    for (i = 0; i < 32; i++) {
        TDrawPos *pos;
        if (g_transparentDrawSlots[i].owner != -1 && (pos = g_transparentDrawSlots[i].entry->handle->pos) != 0) {
            v.x = pos->x - cam.x;
            v.y = 0.0f;
            v.z = pos->z - cam.z;
            PSMTXMultVec(mtx, &v, &v);
            g_transparentDrawSlots[i].dist = v.x * v.x + v.z * v.z;
            g_transparentDrawSlots[i].rank = 0;
        } else {
            g_transparentDrawSlots[i].rank = -1;
        }
    }

    {
        int k;
        for (k = 0; k < 31; k++) {
            TDrawSlot *a = &g_transparentDrawSlots[k];
            if (a->rank != -1) {
                if (a->state == 2 || a->state == 3 || a->state == 4) {
                    int j;
                    for (j = k + 1; j < 32; j++) {
                        if (g_transparentDrawSlots[j].rank != -1) {
                            if (a->dist > g_transparentDrawSlots[j].dist) {
                                a->rank = a->rank + 1;
                            } else {
                                g_transparentDrawSlots[j].rank = g_transparentDrawSlots[j].rank + 1;
                            }
                        }
                    }
                } else {
                    a->rank = -1;
                }
            }
        }
    }

    for (i = 0; i < 32; i++) {
        if (g_transparentDrawSlots[i].owner != -1 && g_transparentDrawSlots[i].state == 1) {
            chain->next = g_transparentDrawSlots[i].entry->handle;
            chain = g_transparentDrawSlots[i].entry->handle;
            break;
        }
    }

    {
        int count = 1;
        int order;
        for (order = 0; order < 7; order++) {
            if (order >= count) {
                break;
            }
            for (i = 0; i < 32; i++) {
                if (g_transparentDrawSlots[i].owner != -1 && order == g_transparentDrawSlots[i].rank) {
                    count++;
                    chain->next = g_transparentDrawSlots[i].entry->handle;
                    chain = g_transparentDrawSlots[i].entry->handle;
                    break;
                }
            }
        }
    }

    chain->next = 0;
    HSD_LObjAddCurrent(g_transparentDrawHead);
    return 1;
}

int TransparentDraw_RemoveByOwner(int owner) {
    int i;

    if (g_transparentDrawActive == 0) {
        return 0;
    }
    if (owner == -1) {
        return 0;
    }

    for (i = 0; i < 32; i++) {
        if (owner == g_transparentDrawSlots[i].owner && g_transparentDrawSlots[i].owner != -1) {
            g_transparentDrawSlots[i].owner = -1;
            g_transparentDrawSlots[i].state = 5;
        }
    }
    return 1;
}
} /* extern "C" */
