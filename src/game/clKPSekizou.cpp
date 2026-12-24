/* clKPSekizou: placed stone statue map effect. */
#include "game/mapeffect/WeatherSystem.h"
#include "game/types/HSD_JObj.h"

#include "game/types/clNormal3D.h"
#include "game/types/clMapEffectParts.h"
#include "game/types/Vec3f.h"

extern "C" {
extern int g_reverseRoundFlag;
void DebugPrintf(const char *, ...);
void Object_GetJObjPositionVec(struct clNormal3D *, Vec3f *);
unsigned char Cull_SphereVisible(Vec3f *, float);
void Object_RenderJObjTree(struct clNormal3D *, int);
void __assert(char *, int, char *);
void Object_SetJObjRotationY(clNormal3D *, float);
}

static inline float HSD_JObjGetTranslationX(HSD_JObj *jobj) {
    if (jobj == 0) {
        __assert("jobj.h", 0x3F1, "jobj");
    }
    return jobj->translate.x;
}

static inline float HSD_JObjGetTranslationY(HSD_JObj *jobj) {
    if (jobj == 0) {
        __assert("jobj.h", 0x3FD, "jobj");
    }
    return jobj->translate.y;
}

static inline float HSD_JObjGetTranslationZ(HSD_JObj *jobj) {
    if (jobj == 0) {
        __assert("jobj.h", 0x409, "jobj");
    }
    return jobj->translate.z;
}

#include "game/types/clKPSekizou.h"

clKPSekizou::clKPSekizou(HSD_JObj *at) {
    DebugPrintf(" CreateMapEffect : clKPSekizou\n");
    model = 0;
    model = new clNormal3D("KP_sekizou.dat", 0);
    if (model) {
        if (at) {
            model->SetJObjPositionX(HSD_JObjGetTranslationX(at));
            model->SetJObjPositionY(HSD_JObjGetTranslationY(at));
            model->SetJObjPositionZ(HSD_JObjGetTranslationZ(at));
        }
        if (g_reverseRoundFlag == 0) {
            Object_SetJObjRotationY(model, -0.785398f);
        } else {
            Object_SetJObjRotationY(model, 1.570796f);
        }
    }
}

clKPSekizou::~clKPSekizou() {
    SoundMgr_Stop(0x34);
    if (model) {
        delete model;
    }
    DebugPrintf(" DeleteMapEffect : clKPSekizou\n");
}

void clKPSekizou::Update() {}

void clKPSekizou::Draw() {
    Vec3f pos;
    if (model) {
        Object_GetJObjPositionVec(model, &pos);
        if (Cull_SphereVisible(&pos, 450.0f)) {
            Object_RenderJObjTree(model, 7);
        }
    }
}
