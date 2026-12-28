/*
 * 0x80171754..0x8017218C: clLensFlare, a screen-space flare that follows a
 * world position (a sun joint): draw, update, destructor and two
 * constructors. Update turns the flare toward the anchor's screen position
 * and fades it in while the anchor is on screen and not covered (its ZProbe
 * reads the far plane there) and out otherwise. Real C++ ctors for their EH
 * actions. Deferred generation emits the definitions in reverse source order;
 * the compiler owns the vtable and RTTI. Mangled names are bridged in
 * tools/extab_user_renames.json.
 */

#include "game/miyazakishare/DListUtil.h"
#include "game/types/clCamera.h"
#include "game/Scene3D.h"
#include "game/types/Vec.h"

#include "game/types/HSD_JObj.h"

#include "game/types/HSD_DObj.h"

#include <dolphin/gx/GXStruct.h> /* GXRenderModeObj */

#include "game/types/CameraFrustum.h"

#include "game/types/clNormal3D.h"

#include "game/types/clLensFlare.h"

extern "C" {
/* SDK, C library and runtime prototypes: this unit cannot include the dolphin
 * or MSL headers (they clash with the game's Vec/Mtx types or are not on its
 * include path), and no shared game header declares these. */
extern GXRenderModeObj HSD_VIData;
void __assert(char *, int, char *);
#include "game/Debug.h"
#include "game/clNormal3D.h"
#include "sysdolphin/baselib/jobj.h"
/* miyazakishare.cpp's */
void MObj_SetRenderModeFlags(struct HSD_MObj *mobj, unsigned int flags);
/* baselib/dobj.h would redefine types/HSD_DObj.h */
void HSD_DObjSetFlags(HSD_DObj *, int);
void HSD_DObjClearFlags(HSD_DObj *, int);
#include "game/clGame.h"
/* SDK and C library prototypes; see the note above */
#include "game/types/mtx_fns.h"
double atan2(double, double);
}

static inline void HSD_JObjGetTranslation(HSD_JObj *jobj, Vec *translate) {
    if (jobj == 0) {
        __assert("jobj.h", 0x3E4, "jobj");
    }
    if (translate == 0) {
        __assert("jobj.h", 0x3E5, "translate");
    }
    *translate = jobj->translate;
}

static inline void *HSD_DObjGetMObj(HSD_DObj *dobj) {
    return dobj ? dobj->mobj : 0;
}

static inline HSD_DObj *HSD_DObjGetNext(HSD_DObj *dobj) {
    if (dobj != 0) {
        return dobj->next;
    }
    return 0;
}

static void SetScreenSize(clLensFlare *self);

clLensFlare::clLensFlare(const char *res, float x, float y, float z, float scale, float spread) {
    HSD_DObj *dobj;

    DebugPrintf(" CreateMapEffect : clLensFlare\n");
    model = 0;
    for (int i = 0; i < 10; i++) {
        dobjs[i] = 0;
    }
    dobjCount = 0;
    alpha = 0xFF;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    edge.x = 0.0f;
    edge.y = 0.0f;
    edge.z = 0.0f;
    edgeNeg.x = 0.0f;
    edgeNeg.y = 0.0f;
    edgeNeg.z = 0.0f;
    probe.active = 0;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    this->scale = scale;
    this->spread = spread;
    SetScreenSize(this);
    MObjDefaultClass_Override();
    model = new clNormal3D(res, 0);
    MObjDefaultClass_Restore();
    if (model) {
        model->SetJObjScaleXYZ(0.01f, 0.01f, 0.01f);
        for (dobj = HSD_JObjGetDObj(model->GetRootJObj()); dobj; dobj = HSD_DObjGetNext(dobj)) {
            if (dobjCount < 10) {
                MObj_SetRenderModeFlags((HSD_MObj *)HSD_DObjGetMObj(dobj), 0x28000000);
                dobjs[dobjCount] = dobj;
                dobjCount++;
            } else {
                HSD_DObjSetFlags(dobj, 1);
            }
        }
    }
}

clLensFlare::clLensFlare(const char *res, HSD_JObj *at, float scale, float spread) {
    HSD_DObj *dobj;

    DebugPrintf(" CreateMapEffect : clLensFlare\n");
    model = 0;
    for (int i = 0; i < 10; i++) {
        dobjs[i] = 0;
    }
    dobjCount = 0;
    alpha = 0xFF;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    edge.x = 0.0f;
    edge.y = 0.0f;
    edge.z = 0.0f;
    edgeNeg.x = 0.0f;
    edgeNeg.y = 0.0f;
    edgeNeg.z = 0.0f;
    probe.active = 0;
    this->scale = scale;
    this->spread = spread;
    if (at) {
        HSD_JObjGetTranslation(at, &pos);
        SetScreenSize(this);
        MObjDefaultClass_Override();
        model = new clNormal3D(res, 0);
        MObjDefaultClass_Restore();
        if (model) {
            model->SetJObjScaleXYZ(0.01f, 0.01f, 0.01f);
            for (dobj = HSD_JObjGetDObj(model->GetRootJObj()); dobj; dobj = HSD_DObjGetNext(dobj)) {
                if (dobjCount < 10) {
                    MObj_SetRenderModeFlags((HSD_MObj *)HSD_DObjGetMObj(dobj), 0x28000000);
                    dobjs[dobjCount] = dobj;
                    dobjCount++;
                } else {
                    HSD_DObjSetFlags(dobj, 1);
                }
            }
        }
    }
}

/* ASSUMED: both constructors copy the frame buffer size through this
 * static function. They expand it, but under -inline deferred its
 * stand-alone copy is generated between the destructor and the second
 * constructor (and dropped by the linker): that pools the unsigned
 * int-to-float double ahead of the "jobj.h" assertion strings. */
static void SetScreenSize(clLensFlare *self) {
    self->screenW = HSD_VIData.fbWidth;
    self->screenH = HSD_VIData.xfbHeight;
}

clLensFlare::~clLensFlare() {
    if (model) {
        delete model;
        model = 0;
    }
    DebugPrintf(" DeleteMapEffect : clLensFlare\n");
}

/* alpha moves 0x20 a frame: down while the anchor is behind the camera or
 * the depth the probe read last frame is nearer than 0xFFFD34, up
 * otherwise. The probe is pointed at the anchor's pixel on the 640x480
 * screen while it is in view. The flare is turned to point along the
 * anchor's direction from the screen centre. */
void clLensFlare::Update() {
    clCamera *scene;
    float(*view)[4];
    float(*proj)[4];
    CameraFrustum *pp;
    Vec v;
    float halfW;
    float halfH;
    int a;

    if (model == 0) {
        probe.active = 0;
        return;
    }
    scene = GetCourseScene3D();
    if (scene == 0) {
        probe.active = 0;
        return;
    }
    view = scene->GetViewMatrix_Cached();
    proj = scene->GetProjMatrix_Cached();
    pp = scene->GetFrustum();
    PSMTXMultVec(view, &pos, &v);
    if (v.z > 0.0f) {
        probe.active = 0;
        alpha -= 0x20;
        a = alpha;
        alpha = a < 0 ? 0 : (a > 0xFF ? 0xFF : a);
        return;
    }
    halfW = -v.z * pp->right.z / pp->right.x;
    halfH = -v.z * pp->bottom.z / pp->bottom.y;
    edge.x = pp->right.z / pp->right.x * (v.x / halfW);
    edge.y = pp->bottom.z / pp->bottom.y * (v.y / halfH);
    edge.z = -1.0f;
    edgeNeg.x = -edge.x;
    edgeNeg.y = -edge.y;
    edgeNeg.z = -1.0f;
    PSMTXMultVec(proj, &edge, &edge);
    PSMTXMultVec(proj, &edgeNeg, &edgeNeg);
    PSVECSubtract(&edgeNeg, &edge, &edgeNeg);
    model->SetJObjRotationZ(4.712389f + (float)atan2(v.y, v.x));
    if (probe.z < 0xFFFD34) {
        alpha -= 0x20;
    } else {
        alpha += 0x20;
    }
    a = alpha;
    alpha = a < 0 ? 0 : (a > 0xFF ? 0xFF : a);
    if (v.x < halfW || v.x > -halfW || v.y > halfH || v.y < -halfH) {
        probe.active = 0;
    } else {
        float d;
        d = (v.x - halfW) / (2.0f * halfW);
        if (d < 0.0f) {
            d = -d;
        }
        probe.x = 640.0f * d;
        d = (v.y - halfH) / (2.0f * halfH);
        if (d < 0.0f) {
            d = -d;
        }
        probe.y = 480.0f * d;
        probe.active = 1;
    }
}

void clLensFlare::Draw() {
    int j;
    unsigned char frame;
    int i;
    float t;

    if (model != 0 && alpha != 0) {
        frame = (float)alpha * spread;
        for (i = 0; i < dobjCount; i++) {
            if (dobjs[i]) {
                for (j = 0; j < dobjCount; j++) {
                    if (j == i) {
                        HSD_DObjClearFlags(dobjs[j], 1);
                    } else {
                        HSD_DObjSetFlags(dobjs[j], 1);
                    }
                }
                MObj_SetAdjustColorAlpha((HSD_MObj *)(HSD_DObjGetMObj(dobjs[i])), frame);
                if (i < 2) {
                    t = 0.0f;
                } else {
                    t = (float)(i - 1) / (float)(dobjCount - 2);
                }
                model->SetJObjPositionXYZ(edgeNeg.x * t + edge.x, edgeNeg.y * t + edge.y,
                                          edgeNeg.z * t + edge.z);
                t = scale * (0.01f * (1.5f * ((float)i / (float)dobjCount) + 1.0f));
                model->SetJObjScaleXYZ(t, t, t);
                model->RenderJObjTree(7);
            }
        }
    }
}
