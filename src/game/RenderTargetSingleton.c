#include "game/types/c_region.h"
C_REGION_BEGIN
/*
 * Ref-counted light set (an HSD LObj) used by the kart preview
 * (0x8013C334..0x8013C4A4), same shape as OrthoCam.
 */

#include "game/types/size_t.h"
#include "game/types/HSD_JObj.h"

#include "game/types/RenderTargetHolder.h"

#include "game/types/CharacterData.h"


RenderTargetHolder *g_previewLight;
unsigned int g_previewLightRefCount;
#include "game/types/hsd_desc.h"
/* The preview light HSD_LObjLoadDesc builds (.data): a point position, a
 * directional light, and the ambient light that heads the list; then the
 * shininess the directional light points at (.sdata). */
float g_previewLightShininess = 16.0f;
BuiltinWObjDesc g_previewLightPosDesc = {
    0, { 0.0f, 0.0f, 1.0f }, 0
};
BuiltinLightDesc g_previewLightDirDesc = {
    0, 0, 0x000D, 0, { 0xFF, 0xFF, 0xFF, 0xFF },
    &g_previewLightPosDesc, 0, (void *)&g_previewLightShininess
};
/* a light descriptor followed by one zero word */
typedef struct BuiltinLightDescPad {
    BuiltinLightDesc desc;
    unsigned int pad1C;
} BuiltinLightDescPad;
BuiltinLightDescPad g_renderTargetLightDesc = {
    { 0, &g_previewLightDirDesc, 0x0004, 0, { 0x80, 0x80, 0x80, 0xFF },
    0, 0, 0 }, 0
};
extern char lbl_806D76D0[];
extern char lbl_806D76D8[];
extern float lbl_806D76E0;
extern float lbl_806D76E4;
extern char __vt__13clCSKartModel[];
extern char __vt__18clCSModelInterface[];

extern void HSD_LObjDeleteCurrentAll(int);
extern void HSD_LObjAddCurrent(void *rt);
extern void HSD_LObjRemoveAll(void *rt);
extern void *HSD_LObjLoadDesc(void *desc);
extern void *Alloc(unsigned int size);
extern void MemoryManager_TimedFree(void *p);
extern void Object_SetColorAlphaOnly(void *obj, float a, int);
extern void Object_SetColorRGBA(void *obj, int, float r, float g, float b, float a);
extern void Object_SetJObjRotationY(void *obj, float r);
extern void Object_SetJObjRotationX(void *obj, float r);
extern void Object_SetJObjScaleXYZ(void *obj, float x, float y, float z);
extern void *OrthoCam_GetView(void);
extern void CamView_ShiftFrustum(void *cam, float x, float y);
extern unsigned char CamView_Begin(void *cam);
extern void CamView_SetupLights(void *cam);
extern void CamView_End(void *cam);
extern void OrthoCam_Release(void);
extern void Object_RenderJObjTree(void *obj, int flags);
extern void __assert(char *file, int line, char *expr);
extern void HSD_JObjSetupMatrixSub(HSD_JObj *jobj);
extern void Object_SetAnimBinding(void *obj, void *anim, int);
extern void Object_DriveAnimMatrix(void *obj);
extern void clNormal3D_SetScale(void *obj, float frame, void *anim, float a, float b, float c);
extern void *Archive_GetRootJObj(void *obj);
extern void ObjectTree_BlendOrCopy_Timed(void *obj, void *a, void *b, float t, int);
extern void clNormal3D_Exec(void *obj);
extern CharacterData *GetCharacterDataEntry(int chara);
extern void HSD_JObjClearFlags(HSD_JObj *jobj, int flags);
extern void HSD_JObjSetFlags(HSD_JObj *jobj, int flags);
extern void Object_DtorWithGXSync(void *obj, int flag);

void PreviewLight_Deactivate(RenderTargetHolder *h) {
    if (h->active) {
        h->active = 0;
    }
}

int PreviewLight_Apply(RenderTargetHolder *h) {
    if (!h->rt) {
        return 0;
    }
    if (h->active) {
        return 1;
    }
    HSD_LObjDeleteCurrentAll(0);
    HSD_LObjAddCurrent(h->rt);
    h->active = 1;
    return 1;
}

RenderTargetHolder *PreviewLight_Get(void) {
    return g_previewLight;
}

static inline void RenderTargetHolder_Free(RenderTargetHolder *h) {
    if (h) {
        if (h->rt) {
            HSD_LObjRemoveAll(h->rt);
        }
        MemoryManager_TimedFree(h);
    }
}

void PreviewLight_Release(void) {
    if (g_previewLightRefCount != 0) {
        if (--g_previewLightRefCount == 0) {
            RenderTargetHolder_Free(g_previewLight);
            g_previewLight = 0;
        }
    }
}

C_REGION_END
#pragma cplusplus on
void *operator new(size_t size);
void operator delete(void *p);
struct RenderTargetObj {
    unsigned char active;
    void *rt;
    RenderTargetObj() {
        active = 0;
        rt = HSD_LObjLoadDesc(&g_renderTargetLightDesc);
    }
};

extern "C" int PreviewLight_Acquire(void) {
    if (g_previewLightRefCount == 0) {
        RenderTargetObj *h = new RenderTargetObj;
        g_previewLight = (RenderTargetHolder *)h;
        if (h == 0) {
            return 0;
        }
    }
    g_previewLightRefCount++;
    return 1;
}

