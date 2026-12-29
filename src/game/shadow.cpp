#include "game/shadow.h"
#include "game/types/HSD_LObj.h"
#include "game/types/HSD_JObj.h"
#include "sysdolphin/baselib/debug.h"
#include "game/Debug.h"
#include "sysdolphin/baselib/shadow.h"
#include "sysdolphin/baselib/cobj.h"
#include "game/types/clShadow.h"
#include "sysdolphin/baselib/initialize.h"
#include "game/types/ScopedTimer.h"
#include "sysdolphin/baselib/mtx.h"
/* clShadow methods and constructor, 0x8003A764..0x8003AC84.
 * Deferred generation emits the definitions below in reverse source order.
 * clCallback keeps its out-of-line destructor in callback.cpp; each TU
 * emits its own RTTI record, as in the original shadow.cpp/callback.cpp.
 */

struct SRSList { SRSList *next; struct HSD_JObj *data; };
struct HSD_CObj;

/* sysdolphin's shadow, as libs/melee/src/sysdolphin/baselib/shadow.h has it
 * (the game's sysdolphin/baselib/shadow.h only declares the functions).
 * intensity is the shadow's grey level; the game keeps its light in
 * user_data, here lobj. */
struct HSD_Shadow {
    SRSList *objects;
    HSD_CObj *camera;          /* 0x04 */
    struct HSD_TObj *texture;  /* 0x08 */
    float scaleS, scaleT;      /* 0x0C */
    float transS, transT;      /* 0x14 */
    int active;                /* 0x1C */
    unsigned char intensity;   /* 0x20 */
    HSD_LObj *lobj;            /* 0x24, user_data */
};

static void HSD_ShadowSetLObj(HSD_Shadow *shadow, HSD_LObj *lobj) {
    if (shadow == 0) {
        __assert("shadow.h", 0x76, "shadow");
    }
    shadow->lobj = lobj;
}

static void HSD_ShadowSetIntensity(HSD_Shadow *shadow, unsigned char intensity) {
    if (shadow == 0) {
        __assert("shadow.h", 0x67, "shadow");
    }
    shadow->intensity = intensity;
}

extern "C" {
/* sysdolphin's HSD_ViewingRect (shadow.c). */
struct HSD_ViewingRect {
    Vec origin, up_v, right_v, eye_v, eye_vn;
    float distance;
    float top, bottom, left, right;
    int bits;
};
}

clShadow::clShadow(float far, float near, int width, int height, HSD_LObj *lobj) :
    m_shadow(0), m_lobj(lobj), m_width(width), m_height(height) {
    m_shadow = HSD_ShadowAlloc();
    HSD_ShadowSetLObj(m_shadow, m_lobj);
    switch (m_lobj->flags & LOBJ_TYPE_MASK) {
    case LOBJ_INFINITE:
        HSD_CObjSetProjectionType(m_shadow->camera, PROJ_ORTHO);
        DebugPrintf("LOBJ_INFINITE\n");
        break;
    case LOBJ_POINT:
    case LOBJ_SPOT:
        HSD_CObjSetProjectionType(m_shadow->camera, PROJ_FRUSTUM);
        DebugPrintf("LOBJ_POINT or SPOT\n");
        break;
    default:
        HSD_ASSERT(0x28, 0);
        break;
    }
    HSD_ShadowSetSize(m_shadow, m_width, m_height);
    HSD_CObjSetNear(m_shadow->camera, near);
    HSD_CObjSetFar(m_shadow->camera, far);
    HSD_ShadowSetActive(m_shadow, 1);
    HSD_ShadowSetIntensity(m_shadow, 0x80);
    interest.x = interest.y = interest.z = 0.0f;
}

clShadow::~clShadow() {
    HSD_ShadowRemove(m_shadow);
    m_shadow = 0;
}

void clShadow::AddObject(HSD_JObj *jobj) {
    if (jobj == 0 || m_shadow == 0) {
        return;
    }
    HSD_ShadowAddObject(m_shadow, jobj);
}

void clShadow::DeleteObject(HSD_JObj *jobj) {
    if (jobj == 0 || m_shadow == 0) {
        return;
    }
    HSD_ShadowDeleteObject(m_shadow, jobj);
}

void clShadow::Exec() {
    ScopedTimer timer(METRIC_SHADOW);
    if (m_shadow->objects == 0) {
        return;
    }
    if (m_lobj != 0) {
        Render();
    }
}

/* ASSUMED: "shadow" (the condition text of shadow.h's assertions) is numbered
 * between the constants of Render and the timer's 1e6 of Exec, so a function
 * that uses one of the shadow.h accessors was generated between the two and
 * left no code. Which accessor and what else the function did is not
 * visible. */
void clShadow::SetLight(HSD_LObj *lobj) {
    m_lobj = lobj;
    HSD_ShadowSetLObj(m_shadow, lobj);
}

/* The body of Exec. An ordinary member defined behind it: with deferred
 * inlining it is generated first (its five constants open the file's
 * .sdata2 0x806D24A8), expanded into Exec, and the copy is dropped by the
 * linker because nothing calls it. */
void clShadow::Render() {
    HSD_ViewingRect rect;
    Vec pos;
    Vec up;

    HSD_CObjSetInterest(m_shadow->camera, &interest);
    HSD_ShadowSetEyeFromLight(m_shadow, m_lobj, 100.0f);
    HSD_CObjGetEyePosition(m_shadow->camera, &pos);
    HSD_CObjGetUpVector(m_shadow->camera, &up);
    HSD_ViewingRectInit(&rect, &pos, &interest, &up, (m_lobj->flags & LOBJ_TYPE_MASK) != LOBJ_INFINITE);
    for (SRSList *node = m_shadow->objects; node != 0; node = node->next) {
        HSD_MtxGetTranslate(node->data->mtx, &pos.x);
        float dx = pos.x - interest.x;
        float dy = pos.y - interest.y;
        float dz = pos.z - interest.z;
        if (dx * dx + dy * dy + dz * dz < 90000.0f) {
            HSD_ViewingRectAddSphere(&rect, &pos, 15.0f);
        }
    }
    if (HSD_ViewingRectCheck(&rect)) {
        HSD_ShadowSetViewingRect(m_shadow, rect.top, rect.bottom, rect.left, rect.right);
    } else {
        HSD_ShadowSetViewingRect(m_shadow, 15.0f, -10.0f, -10.0f, 10.0f);
    }
    HSD_StartRender(3);
    HSD_ShadowInit(m_shadow);
    HSD_ShadowStartRender(m_shadow);
    HSD_ShadowEndRender(m_shadow);
    HSD_EndRender();
}

void clShadow::SetViewport(float x, float y, float z, float dx, float dy, float dz) {
    interest.x = x;
    interest.y = y;
    interest.z = z;
    direction.x = dx;
    direction.y = dy;
    direction.z = dz;
}
