/*
 * The scene light pool, 0x80065990..0x8006609C (the file name is an old
 * guess; SceneDrawList.cpp holds the rest). A slot table
 * (g_sceneLightSlots, 32 slots of 0x14 bytes in .bss) holds the lights
 * that SceneLights_RegisterArchive copied out of scene archives, each as an
 * HSD light (SceneLightEntry). Each frame SceneLights_SelectNearest makes
 * the current HSD lights: the state 0 light (the ambient one), the first
 * state 1 light, then up to 7 of the state 2-4 lights nearest the camera
 * in XZ.
 *
 * Functions:
 *   0x80065990 SceneLightEntry_Init        (0x1E4)
 *   0x80065B74 SceneLightEntry::~SceneLightEntry      (0xE8)
 *   0x80065C5C SceneLightEntry::SceneLightEntry       (0x40)
 *   0x80065C9C SceneLights_SelectNearest  (0x33C)
 *   0x80065FD8 SceneLights_RemoveByOwner    (0xC4)
 */

#include "game/TransparentDraw.h"
#include "game/types/clCamera.h"
#include "game/types/Vec.h"
#include "game/Scene3D.h"
#include "game/types/SceneLightEntry.h"
#include "game/types/SceneLightSlot.h"
#include "game/types/operator_new.h"
#include "game/clGame.h"
#include "game/types/mtx_fns.h"
extern "C" {


/* slot table row (0x14 bytes) */

extern unsigned char g_sceneLightsActive;  /* .sbss: the pool is set up (SceneLights_Init) */
extern SceneLightObj *g_sceneLightsHead;      /* .sbss: head of the current light chain */
extern SceneLightSlot g_sceneLightSlots[SCENE_LIGHT_SLOTS];  /* .bss: slot table */

/* sysdolphin/baselib/lobj.h returns struct HSD_LObj *; this unit keeps the light as its SceneLightObj view */
extern SceneLightObj *HSD_LObjLoadDesc(void *);
/* see HSD_LObjLoadDesc: lobj.h takes void * / struct HSD_LObj *, this unit its SceneLightObj view */
extern void HSD_LObjDeleteCurrentAll(int);
extern void HSD_LObjAddCurrent(SceneLightObj *);


/* Light types (HSD LOBJ_TYPE_MASK). */
enum { TDRAW_LIGHT_INFINITE = 1, TDRAW_LIGHT_POINT = 2, TDRAW_LIGHT_SPOT = 3 };

/* The handle release mirrors the canonical HSD ref_DEC / hsdDelete inlines
 * (object.h / class.h). */
} /* extern "C" */

int SceneLights_RemoveByOwner(int owner) {
    int i;

    if (g_sceneLightsActive == 0) {
        return 0;
    }
    if (owner == -1) {
        return 0;
    }

    for (i = 0; i < SCENE_LIGHT_SLOTS; i++) {
        if (owner == g_sceneLightSlots[i].owner && g_sceneLightSlots[i].owner != -1) {
            g_sceneLightSlots[i].owner = -1;
            g_sceneLightSlots[i].state = 5;
        }
    }
    return 1;
}

/* Rebuilds HSD's current light list from the slots in use: the first
 * state-0 slot heads it, then the first state-1 slot, then the slots in
 * states 2..4 nearest the camera on the ground plane (camera space x/z),
 * nearest first, at most 7. 0 when lights are off or no slot heads it. */
int SceneLights_SelectNearest() {
    SceneLightObj *chain;
    int i;
    float mtx[3][4];
    Vec cam;
    Vec v;

    if (g_sceneLightsActive == 0) {
        return 0;
    }

    g_sceneLightsHead = 0;

    {
        int n;
        for (n = 0; n < SCENE_LIGHT_SLOTS; n++) {
            if (g_sceneLightSlots[n].owner != -1 && g_sceneLightSlots[n].state == 0) {
                g_sceneLightsHead = g_sceneLightSlots[n].entry->handle;
                chain = g_sceneLightsHead;
                break;
            }
        }
    }

    HSD_LObjDeleteCurrentAll(0);

    if (g_sceneLightsHead == 0) {
        return 0;
    }

    PSMTXCopy(GetCourseScene3D()->GetViewMatrix_Cached(), mtx);
    mtx[2][3] = 0.0f;
    mtx[1][3] = 0.0f;
    mtx[0][3] = 0.0f;
    GetCourseScene3D()->GetEyePosition(&cam);

    for (i = 0; i < SCENE_LIGHT_SLOTS; i++) {
        SceneLightPos *pos;
        if (g_sceneLightSlots[i].owner != -1 &&
            (pos = g_sceneLightSlots[i].entry->handle->pos) != 0) {
            v.x = pos->x - cam.x;
            v.y = 0.0f;
            v.z = pos->z - cam.z;
            PSMTXMultVec(mtx, &v, &v);
            g_sceneLightSlots[i].dist = v.x * v.x + v.z * v.z;
            g_sceneLightSlots[i].rank = 0;
        } else {
            g_sceneLightSlots[i].rank = -1;
        }
    }

    {
        int k;
        for (k = 0; k < SCENE_LIGHT_SLOTS - 1; k++) {
            SceneLightSlot *a = &g_sceneLightSlots[k];
            if (a->rank != -1) {
                if (a->state == 2 || a->state == 3 || a->state == 4) {
                    int j;
                    for (j = k + 1; j < SCENE_LIGHT_SLOTS; j++) {
                        if (g_sceneLightSlots[j].rank != -1) {
                            if (a->dist > g_sceneLightSlots[j].dist) {
                                a->rank = a->rank + 1;
                            } else {
                                g_sceneLightSlots[j].rank = g_sceneLightSlots[j].rank + 1;
                            }
                        }
                    }
                } else {
                    a->rank = -1;
                }
            }
        }
    }

    for (i = 0; i < SCENE_LIGHT_SLOTS; i++) {
        if (g_sceneLightSlots[i].owner != -1 && g_sceneLightSlots[i].state == 1) {
            chain->next = g_sceneLightSlots[i].entry->handle;
            chain = g_sceneLightSlots[i].entry->handle;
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
            for (i = 0; i < SCENE_LIGHT_SLOTS; i++) {
                if (g_sceneLightSlots[i].owner != -1 && order == g_sceneLightSlots[i].rank) {
                    count++;
                    chain->next = g_sceneLightSlots[i].entry->handle;
                    chain = g_sceneLightSlots[i].entry->handle;
                    break;
                }
            }
        }
    }

    chain->next = 0;
    HSD_LObjAddCurrent(g_sceneLightsHead);
    return 1;
}

/* An empty entry: no light object, a grey (0x7F) light description. */
SceneLightEntry::SceneLightEntry() {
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
    desc.u.data = 0;
}

inline int SceneLightObj::RefDec() {
    unsigned char unreferenced;
    if ((unreferenced = (refcount == (unsigned short)0xFFFF))) {
        return unreferenced;
    }
    return refcount-- == 0;
}

static inline void SceneLight_Delete(SceneLightObj *obj) {
    if (obj != 0) {
        obj->vt->fn30(obj);
        obj->vt->fn34(obj);
    }
}

static inline void SceneLight_Unref(SceneLightObj *obj) {
    if (obj != 0 && obj->RefDec()) {
        SceneLight_Delete(obj);
    }
}

SceneLightEntry::~SceneLightEntry() {
    if (handle != 0) {
        handle->next = 0;
        SceneLight_Unref(handle);
        handle = 0;
    }
}

/* Copies desc (and its position, interest and the infinite / point / spot
 * parameters) into the entry and loads the light from the copy. 0 when the
 * entry has a light already. */
int SceneLightEntry_Init(SceneLightEntry *self, BuiltinLightDesc *desc) {
    if (self->handle != 0) {
        return 0;
    }

    self->desc.class_name = 0;
    self->desc.next = 0;
    self->desc.flags = desc->flags;
    self->desc.attnflags = desc->attnflags;
    for (int k = 0; k < 4; k++) {
        self->desc.color[k] = desc->color[k];
    }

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
        self->desc.u.shininess = &self->shininess;
        self->shininess = *desc->u.shininess;
        break;
    case TDRAW_LIGHT_POINT:
        self->desc.u.point = &self->point;
        self->point.ref_br = desc->u.point->ref_br;
        self->point.ref_dist = desc->u.point->ref_dist;
        self->point.dist_func = desc->u.point->dist_func;
        break;
    case TDRAW_LIGHT_SPOT:
        self->desc.u.spot = &self->spot;
        self->spot.cutoff = desc->u.spot->cutoff;
        self->spot.spot_func = desc->u.spot->spot_func;
        self->spot.ref_br = desc->u.spot->ref_br;
        self->spot.ref_dist = desc->u.spot->ref_dist;
        self->spot.dist_func = desc->u.spot->dist_func;
        break;
    default:
        self->desc.u.data = 0;
        break;
    }

    self->handle = HSD_LObjLoadDesc(&self->desc);
    return 1;
}
