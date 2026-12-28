/*
 * Ref-counted light set (an HSD LObj) used by the kart preview
 * (0x8013C334..0x8013C4A4), same shape as OrthoCam.
 */

#include "game/types/size_t.h"
#include "game/clNormal3D.h"
#include "game/types/HSD_JObj.h"

#include "game/types/PreviewLight.h"
#include "game/PreviewLight.h"

#include "game/types/CharacterData.h"
#include "game/types/operator_new.h"

#include "game/types/hsd_desc.h"
#include "sysdolphin/baselib/lobj.h"
#include "game/types/operator_new.h"
#include "game/OrthoCam.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/jobj.h"
#include "game/clGame.h"
extern "C" {
/* Written in the reverse of their .sbss order: C++ places them backwards. */
unsigned int g_previewLightRefCount;
PreviewLight *g_previewLight;
/* The preview light HSD_LObjLoadDesc builds (.data): a point position, a
 * directional light, and the ambient light that heads the list; then the
 * shininess the directional light points at (.sdata). */
float g_previewLightShininess = 16.0f;
BuiltinWObjDesc g_previewLightPosDesc = {
    0, { 0.0f, 0.0f, 1.0f }, 0
};
BuiltinLightDesc g_previewLightDirDesc = {
    0, 0, 0x000D, 0, { 0xFF, 0xFF, 0xFF, 0xFF },
    &g_previewLightPosDesc, 0, &g_previewLightShininess
};
/* a light descriptor followed by one zero word */
struct BuiltinLightDescPad {
    BuiltinLightDesc desc;
    unsigned int pad1C;
};
BuiltinLightDescPad g_previewLightAmbientDesc = {
    { 0, &g_previewLightDirDesc, 0x0004, 0, { 0x80, 0x80, 0x80, 0xFF },
    0, 0, 0 }, 0
};
}

inline PreviewLight::PreviewLight() {
    active = 0;
    lobj = HSD_LObjLoadDesc(&g_previewLightAmbientDesc);
}

extern "C" int PreviewLight_Acquire() {
    if (g_previewLightRefCount == 0) {
        PreviewLight *h = new PreviewLight;
        g_previewLight = h;
        if (h == 0) {
            return 0;
        }
    }
    g_previewLightRefCount++;
    return 1;
}

inline void PreviewLight::Free() {
    if (this) {
        if (this->lobj) {
            HSD_LObjRemoveAll(this->lobj);
        }
        delete this;
    }
}

void PreviewLight_Release() {
    if (g_previewLightRefCount != 0) {
        if (--g_previewLightRefCount == 0) {
            g_previewLight->Free();
            g_previewLight = 0;
        }
    }
}

PreviewLight *PreviewLight_Get() {
    return g_previewLight;
}

int PreviewLight::Apply() {
    if (!this->lobj) {
        return 0;
    }
    if (this->active) {
        return 1;
    }
    HSD_LObjDeleteCurrentAll(0);
    HSD_LObjAddCurrent(this->lobj);
    this->active = 1;
    return 1;
}

void PreviewLight::Deactivate() {
    if (this->active) {
        this->active = 0;
    }
}
