/* --- owned .data 0x8048E4E8..0x8048E548 (tools/own_data.py) --- */
extern "C" {
#include "game/types/size_t.h"
#include "game/types/hsd_desc.h"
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

#include "game/types/HsdRefObj.h"
#include "game/OrthoCam.h"

typedef struct CamHolder {
    int pad0;
    HsdRefObj *obj;
    void Free();
} CamHolder;

/* C++ lays .sbss out in reverse definition order. */
unsigned int g_orthoCamRefCount;
CamView *g_orthoCamView;

extern float HSD_CObjGetNear(void *cobj);
extern double atan(double);
extern double tan(double);
extern void HSD_CObjSetFrustum(void *cobj, float a, float b, float c, float d);
extern void HSD_CObjGetPerspective(void *cobj, float *a, float *b);
extern void *HSD_CObjLoadDesc(void *desc);
extern void HSD_CObjEndCurrent(void);
extern void HSD_LObjSetupInit(void *cobj);
extern void HSD_CObjSetCurrent(void *cobj);
#include "game/MemoryManager_Alloc.h"

float CamView::GetFov() {
    if (this->cobj == 0) {
        return 0.0f;
    }
    return 2.0f * (float)atan(this->c / HSD_CObjGetNear(this->cobj));
}

float CamView::GetAspect() {
    if (this->cobj == 0) {
        return 0.0f;
    }
    return (this->a - this->b) / (this->d - this->c);
}

void CamView::ShiftFrustum(float x, float y) {
    float dx;
    float dy;
    if (this->cobj) {
        dx = ((x - 320.0f) / 640.0f) * (this->a - this->b);
        dy = ((y - 240.0f) / 480.0f) * (this->c - this->d);
        HSD_CObjSetFrustum(this->cobj, this->c + dy, this->d + dy, this->a + dx, this->b + dx);
    }
}

void CamView::End() {
    if (this->active) {
        HSD_CObjEndCurrent();
        if (this->cobj) {
            HSD_CObjSetFrustum(this->cobj, this->c, this->d, this->a, this->b);
        }
        this->active = 0;
    }
}

void CamView::SetupLights() {
    if (this->cobj && this->active) {
        HSD_LObjSetupInit(this->cobj);
    }
}

unsigned char CamView::Begin() {
    void *cobj = this->cobj;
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

CamView *OrthoCam_GetView(void) {
    return g_orthoCamView;
}

static inline int HSDObj_RefDec(HsdRefObj *o) {
    unsigned char ret = o->ref == (unsigned short)-1;
    if (ret) {
        return ret;
    }
    return (unsigned char)(o->ref-- == 0);
}

static inline void HSDObj_Release(HsdRefObj *o) {
    if (o) {
        o->klass->release(o);
        o->klass->destroy(o);
    }
}

static inline void HSDObj_Unref(HsdRefObj *o) {
    if (o == 0) {
        return;
    }
    if (HSDObj_RefDec(o)) {
        HSDObj_Release(o);
    }
}

inline void CamHolder::Free() {
    if (this) {
        if (this->obj) {
            HSDObj_Unref(this->obj);
        }
        MemoryManager_TimedFree(this);
    }
}

void OrthoCam_Release(void) {
    if (g_orthoCamRefCount != 0) {
        if (--g_orthoCamRefCount == 0) {
            ((CamHolder *)g_orthoCamView)->Free();
            g_orthoCamView = 0;
        }
    }
}

} /* extern "C" */

void *operator new(size_t size);
void operator delete(void *p);

struct OrthoCamObj {
    unsigned char active;
    void *cobj;
    float a;
    float b;
    float c;
    float d;

    OrthoCamObj() {
        float sx;
        float sy;
        float aspect;
        active = 0;
        cobj = HSD_CObjLoadDesc(&g_orthoCamDesc);
        if (cobj) {
            HSD_CObjGetPerspective(cobj, &sx, &sy);
            aspect = HSD_CObjGetNear(cobj);
            sx = tan(0.5f * (0.017453292f * sx));
            b = aspect * (sx * sy);
            c = aspect * sx;
            a = -b;
            d = -c;
            HSD_CObjSetFrustum(cobj, c, d, a, b);
        }
    }
};

extern "C" int OrthoCam_Acquire(void) {
    if (g_orthoCamRefCount == 0) {
        OrthoCamObj *v = new OrthoCamObj;
        g_orthoCamView = (CamView *)v;
        if (v == 0) {
            return 0;
        }
    }
    g_orthoCamRefCount++;
    return 1;
}

