/*
 * Ref-counted light set (an HSD LObj) used by the kart preview
 * (0x8013C334..0x8013C4A4), same shape as OrthoCam.
 */

#include "game/types/size_t.h"
#include "game/clNormal3D.h"
#include "game/types/HSD_JObj.h"

#include "game/types/RenderTargetHolder.h"
#include "game/PreviewLight.h"

#include "game/types/CharacterData.h"

extern "C" {
/* Written in the reverse of their .sbss order: C++ places them backwards. */
unsigned int g_previewLightRefCount;
RenderTargetHolder *g_previewLight;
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

extern void HSD_LObjDeleteCurrentAll(int);
extern void HSD_LObjAddCurrent(void *rt);
extern void HSD_LObjRemoveAll(void *rt);
extern void *HSD_LObjLoadDesc(void *desc);
#include "game/MemoryManager_Alloc.h"
#include "game/OrthoCam.h"
extern void __assert(char *file, int line, char *expr);
extern void HSD_JObjSetupMatrixSub(HSD_JObj *jobj);
#include "game/clGame.h"
extern void HSD_JObjClearFlags(HSD_JObj *jobj, int flags);
extern void HSD_JObjSetFlags(HSD_JObj *jobj, int flags);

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

inline void RenderTargetHolder::Free() {
    if (this) {
        if (this->rt) {
            HSD_LObjRemoveAll(this->rt);
        }
        MemoryManager_TimedFree(this);
    }
}

void PreviewLight_Release(void) {
    if (g_previewLightRefCount != 0) {
        if (--g_previewLightRefCount == 0) {
            g_previewLight->Free();
            g_previewLight = 0;
        }
    }
}

}

void *operator new(size_t size);
void operator delete(void *p);

inline RenderTargetHolder::RenderTargetHolder() {
    active = 0;
    rt = HSD_LObjLoadDesc(&g_renderTargetLightDesc);
}

extern "C" int PreviewLight_Acquire(void) {
    if (g_previewLightRefCount == 0) {
        RenderTargetHolder *h = new RenderTargetHolder;
        g_previewLight = h;
        if (h == 0) {
            return 0;
        }
    }
    g_previewLightRefCount++;
    return 1;
}

