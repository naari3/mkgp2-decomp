/* --- owned .data 0x8048E4E8..0x8048E548 (tools/own_data.py) --- */
#include "game/types/size_t.h"
#include "game/types/hsd_desc.h"
#include "game/types/HsdRefObj.h"
#include "game/OrthoCam.h"
#include "sysdolphin/baselib/cobj.h"
#include "game/types/math_fns.h"
#include "sysdolphin/baselib/lobj.h"
#include "game/types/operator_new.h"
#include "game/HsdRefInline.h"
extern "C" {
BuiltinWObjDesc g_orthoCamEyeDesc = { 0, { 0.0f, 0.0f, 1.0f }, 0 };   /* eye */
BuiltinWObjDesc g_orthoCamInterestDesc = { 0, { 0.0f, 0.0f, 0.0f }, 0 };   /* interest */
BuiltinCObjDesc g_orthoCamDesc = {
    0, 0, 1,
    { 0, 640, 0, 480 },
    { 0, 640, 0, 480 },
    &g_orthoCamEyeDesc,
    &g_orthoCamInterestDesc,
    0.0f, 0,
    0.1f, 32768.0f,
    41.53944f, 1.18f
};
/*
 * Orthographic HSD camera wrapper and its ref-counted singleton
 * (0x8013BA90..0x8013BE98). HSD_CObjSetFrustum takes (cobj, top, bottom, left,
 * right) like HSD_CObjSetOrtho.
 */


/* C++ lays .sbss out in reverse definition order. */
unsigned int g_orthoCamRefCount;
CamView *g_orthoCamView;

} /* extern "C" */

#include "game/types/operator_new.h"

/* Loads the camera from g_orthoCamDesc and gives it the frustum of its
 * perspective (fovy and aspect) at the near plane; inactive. */
inline CamView::CamView() {
    float halfTan; /* first the fovy in degrees, then tan(fovy / 2) */
    float aspect;
    float nearZ;
    active = 0;
    cobj = HSD_CObjLoadDesc((HSD_CObjDesc *)&g_orthoCamDesc);
    if (cobj) {
        HSD_CObjGetPerspective(cobj, &halfTan, &aspect);
        nearZ = HSD_CObjGetNear(cobj);
        halfTan = tanf(0.5f * (0.017453292f * halfTan));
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
        if (this->cobj) {
            HsdRef_Unref((HsdRefObj *)this->cobj);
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
    if (this->active) {
        return 1;
    }
    HSD_CObjSetCurrent(cobj);
    this->active = 1;
    return 1;
}

void CamView::SetupLights() {
    if (this->cobj && this->active) {
        HSD_LObjSetupInit(this->cobj);
    }
}

void CamView::End() {
    if (this->active) {
        HSD_CObjEndCurrent();
        if (this->cobj) {
            HSD_CObjSetFrustum(this->cobj, this->top, this->bottom, this->left, this->right);
        }
        this->active = 0;
    }
}

void CamView::ShiftFrustum(float x, float y) {
    float dx;
    float dy;
    if (this->cobj) {
        dx = ((x - 320.0f) / 640.0f) * (this->left - this->right);
        dy = ((y - 240.0f) / 480.0f) * (this->top - this->bottom);
        HSD_CObjSetFrustum(this->cobj, this->top + dy, this->bottom + dy, this->left + dx, this->right + dx);
    }
}

float CamView::GetAspect() {
    if (this->cobj == 0) {
        return 0.0f;
    }
    return (this->left - this->right) / (this->bottom - this->top);
}

float CamView::GetFov() {
    if (this->cobj == 0) {
        return 0.0f;
    }
    return 2.0f * atanf(this->top / HSD_CObjGetNear(this->cobj));
}
