/* clKPSekizou (0x8016FC14..0x8016FE44): the stone statue on the Bowser's
 * Castle course (KP_sekizou.dat), placed at a course joint and turned to
 * -45 degrees, or 90 in the reverse round. It does nothing each frame; deleting it
 * stops sound 0x34. */
#include "sysdolphin/baselib/debug.h"
#include "game/DegToRad.h"
#include "game/RaceSound.h"
#include "game/SoundIds.h"
#include "game/types/HSD_JObj.h"

#include "game/types/clNormal3D.h"
#include "game/types/clMapEffectParts.h"
#include "game/types/Vec.h"
#include "game/clGame.h"
#include "game/Debug.h"
#include "game/clNormal3D.h"
#include "game/Cull_SphereInFrustum.h"
#include "game/JObjInline.h"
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
            model->SetJObjRotationY(DEG_TO_RAD(-45.0f));
        } else {
            model->SetJObjRotationY(DEG_TO_RAD(90.0f));
        }
    }
}

clKPSekizou::~clKPSekizou() {
    SoundMgr_Stop(SE_FIRE_BREATH);
    if (model) {
        delete model;
    }
    DebugPrintf(" DeleteMapEffect : clKPSekizou\n");
}

void clKPSekizou::Update() {}

void clKPSekizou::Draw() {
    Vec pos;
    if (model) {
        model->GetJObjPositionVec(&pos);
        if (Cull_SphereVisible(&pos, 450.0f)) {
            model->RenderJObjTree(7);
        }
    }
}
