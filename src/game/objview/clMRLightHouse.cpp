/* clMRLightHouse (0x80187754..0x8018791C): the lighthouse beam of the Mario
 * Highway course (MRA_lighthouse_C.dat), at a fixed place, turning once
 * every 1000 frames. */
#include "game/DegToRad.h"
#include "game/types/clMapEffectParts.h"
#include "game/types/clNormal3D.h"
#include "game/Debug.h"
#include "game/types/clMRLightHouse.h"
#include "game/clNormal3D.h"

clMRLightHouse::clMRLightHouse() {
    DebugPrintf(" CreateMapEffect : clMRLightHouse\n");
    model = 0;
    rot = 0.0f;
    model = new clNormal3D("MRA_lighthouse_C.dat", 0);
    model->SetJObjPositionXYZ(-1258.0f, 458.0f, -4584.0f);
}

clMRLightHouse::~clMRLightHouse() {
    if (model) {
        delete model;
    }
    DebugPrintf(" DeleteMapEffect : clMRLightHouse\n");
}

void clMRLightHouse::Update() {
    if (model) {
        rot += 0.006283186f;
        if (rot >= MTXDegToRad(360.0f)) {
            rot -= MTXDegToRad(360.0f);
        }
        model->SetJObjRotationY(rot);
    }
}

void clMRLightHouse::Draw() {
    if (model) {
        model->RenderJObjTree(7);
    }
}
