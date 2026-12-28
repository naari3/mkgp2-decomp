/* clDKFallSound (0x8016A2C0..0x8016A654): the waterfall sound on the DK
 * course. The constructor takes the world position of every child joint of
 * the given joint; Update keeps sound 0x2A playing and places it at the
 * position nearest the listener (SoundMgr_SetPosNearest). */
#include "game/mapeffect/WeatherSystem.h"
#include "game/mapobject/mapobject.h"
#include "game/types/clMapEffectParts.h"

#include "game/types/operator_new.h"
#include "game/types/clDKFallSound.h"
extern "C" {
#include "game/MemoryManager_Alloc.h"
}

extern "C" {
#include "sysdolphin/baselib/jobj.h"
}
#include "game/JObjInline.h"

clDKFallSound::clDKFallSound(HSD_JObj *root) {
    DebugPrintf(" CreateMapEffect : clDKFallSound\n");
    positions = 0;
    count = 0;
    playing = 0;
    if (!root) {
        return;
    }
    HSD_JObj *j;
    for (j = (root == 0 ? 0 : root->child); j; j = (j == 0 ? 0 : j->next)) {
        count++;
    }
    if (count) {
        positions = (Vec *)AllocArray(count * sizeof(Vec));
        int i = 0;
        for (j = (root == 0 ? 0 : root->child); j; j = (j == 0 ? 0 : j->next)) {
            if (i >= count) {
                break;
            }
            positions[i].x = HSD_JObjGetMtxPtr(j)[0][3];
            positions[i].y = HSD_JObjGetMtxPtr(j)[1][3];
            positions[i].z = HSD_JObjGetMtxPtr(j)[2][3];
            ++i;
        }
    }
}

clDKFallSound::~clDKFallSound() {
    if (positions) {
        MemoryManager_Free(positions);
    }
    if (playing) {
        SoundMgr_Stop(0x2A);
        playing = 0;
    }
    DebugPrintf(" DeleteMapEffect : clDKFallSound\n");
}

void clDKFallSound::Update() {
    if (count == 0 || positions == 0) {
        return;
    }
    if (!playing) {
        playing = SoundMgr_PlaySE(0x2A);
    }
    SoundMgr_SetPosNearest(0x2A, positions, count);
}
