/* Orthographic HSD camera wrapper and its ref-counted singleton
 * (0x8013BA90..0x8013BE98). HSD_CObjSetFrustum takes (cobj, top, bottom,
 * left, right) like HSD_CObjSetOrtho. */
#include "game/DegToRad.h"
#include "game/types/size_t.h"
#include "game/types/hsd_desc.h"
#include "game/types/HSD_Obj.h"
#include "game/OrthoCam.h"
#include "sysdolphin/baselib/cobj.h"
#include "game/types/math_fns.h"
#include "sysdolphin/baselib/lobj.h"
#include "game/types/operator_new.h"
#include "game/HsdRefInline.h"

/* The camera description (this unit's .data, 0x8048E4E8..0x8048E548). */
extern "C" {
HSD_WObjDesc g_orthoCamEyeDesc = { 0, { 0.0f, 0.0f, 1.0f }, 0 };   /* eye */
HSD_WObjDesc g_orthoCamInterestDesc = { 0, { 0.0f, 0.0f, 0.0f }, 0 };   /* interest */
HSD_CObjDesc g_orthoCamDesc = {
    0, 0, 1,
    { 0, 640, 0, 480 },
    { 0, 640, 0, 480 },
    &g_orthoCamEyeDesc,
    &g_orthoCamInterestDesc,
    0.0f, 0,
    0.1f, 32768.0f,
    41.53944f, 1.18f
};

/* C++ lays .sbss out in reverse definition order. */
unsigned int g_orthoCamRefCount;
CamView *g_orthoCamView;
} /* extern "C" */

/* Loads the camera from g_orthoCamDesc and gives it the frustum of its
 * perspective (fovy and aspect) at the near plane; inactive. */
inline CamView::CamView() {
    float halfTan; /* first the fovy in degrees, then tan(fovy / 2) */
    float aspect;
    active = 0;
    cobj = HSD_CObjLoadDesc(&g_orthoCamDesc);
    if (cobj) {
        HSD_CObjGetPerspective(cobj, &halfTan, &aspect);
        float nearZ = HSD_CObjGetNear(cobj);
        halfTan = tanf(0.5f * (MTXDegToRad(halfTan)));
        right = nearZ * (halfTan * aspect);
        top = nearZ * halfTan;
        left = -right;
        bottom = -top;
        HSD_CObjSetFrustum(cobj, top, bottom, left, right);
    }
}

extern "C" int OrthoCam_Acquire() {
    if (g_orthoCamRefCount == 0) {
        CamView *v = new CamView;
        g_orthoCamView = v;
        if (v == 0) {
            return 0;
        }
    }
    g_orthoCamRefCount++;
    return 1;
}

inline void CamView::Free() {
    if (this) {
        if (cobj) {
            HsdRef_Unref((HSD_Obj *)cobj);
        }
        delete this;
    }
}

void OrthoCam_Release() {
    if (g_orthoCamRefCount != 0) {
        if (--g_orthoCamRefCount == 0) {
            g_orthoCamView->Free();
            g_orthoCamView = 0;
        }
    }
}

CamView *OrthoCam_GetView() {
    return g_orthoCamView;
}

unsigned char CamView::Begin() {
    HSD_CObj *cobj = this->cobj;
    if (cobj == 0) {
        return 0;
    }
    if (active) {
        return 1;
    }
    HSD_CObjSetCurrent(cobj);
    active = 1;
    return 1;
}

void CamView::SetupLights() {
    if (cobj && active) {
        HSD_LObjSetupInit(cobj);
    }
}

void CamView::End() {
    if (active) {
        HSD_CObjEndCurrent();
        if (cobj) {
            HSD_CObjSetFrustum(cobj, top, bottom, left, right);
        }
        active = 0;
    }
}

void CamView::ShiftFrustum(float x, float y) {
    if (cobj) {
        float dx = ((x - 320.0f) / 640.0f) * (left - right);
        float dy = ((y - 240.0f) / 480.0f) * (top - bottom);
        HSD_CObjSetFrustum(cobj, top + dy, bottom + dy, left + dx, right + dx);
    }
}

float CamView::GetAspect() {
    if (cobj == 0) {
        return 0.0f;
    }
    return (left - right) / (bottom - top);
}

float CamView::GetFov() {
    if (cobj == 0) {
        return 0.0f;
    }
    return 2.0f * atanf(top / HSD_CObjGetNear(cobj));
}
